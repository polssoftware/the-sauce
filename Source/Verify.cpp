#include <juce_audio_utils/juce_audio_utils.h>
#include <iostream>
#include <cstring>
#include <stdexcept>
#include <windows.h>

using namespace juce;

void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

int main(int argc, char** argv) try {
    require(argc == 2, "Expected absolute path to The Sauce.vst3");
    ScopedJuceInitialiser_GUI init;
    VST3PluginFormat format;
    OwnedArray<PluginDescription> types;
    format.findAllTypesForFile(types, argv[1]);
    require(types.size() == 1 && types[0]->name == "The Sauce" &&
            types[0]->manufacturerName == "polS Software", "VST3 metadata or scan failure");
    String error;
    auto plugin = format.createInstanceFromDescription(*types[0], 48000, 1024, error);
    if (!plugin) throw std::runtime_error(error.toStdString());
    require(plugin->getLatencySamples() == 0, "Nonzero latency");
    require(plugin->supportsDoublePrecisionProcessing(), "64-bit processing unavailable");
    for (const auto* name : {"In","Master","Smooth","Shine","Punch","Tune","Sauce","Out"}) {
        bool found = false;
        for (auto* param : plugin->getParameters())
            if (param->getName(80) == name && param->isAutomatable()) found = true;
        require(found, name);
    }
    std::unique_ptr<AudioProcessorEditor> editor(plugin->createEditorIfNeeded());
    require(editor != nullptr && editor->getWidth() > 0, "Editor did not open");
    editor->addToDesktop(ComponentPeer::windowHasTitleBar);
    editor->setVisible(true);
    auto pump = [] {
        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    };
    for (int i = 0; i < 24; ++i) { pump(); Sleep(12); }
    std::cout << "PASS VST3 scan, editor and automation metadata\n";
    Random rng(55501);
    uint64 samples = 0;
    auto run = [&](auto precisionTag) {
        using Sample = decltype(precisionTag);
        for (const int channels : {1,2}) {
            plugin->releaseResources();
            const auto set = channels == 1 ? AudioChannelSet::mono() : AudioChannelSet::stereo();
            require(plugin->setBusesLayout({{set},{set}}), "Bus configuration rejected");
            plugin->setProcessingPrecision(sizeof(Sample) == 8 ? AudioProcessor::doublePrecision : AudioProcessor::singlePrecision);
            for (const double rate : {44100.,48000.,96000.,192000.}) {
                plugin->releaseResources();
                plugin->prepareToPlay(rate, 1024);
                for (bool offline : {false,true}) {
                    plugin->setNonRealtime(offline);
                    for (bool bypass : {false,true}) {
                        if (auto* flag = plugin->getBypassParameter()) flag->setValueNotifyingHost(bypass ? 1.f : 0.f);
                        for (const int block : {1,31,128,257,1024}) {
                            for (int signal = 0; signal < 6; ++signal) {
                                AudioBuffer<Sample> input(channels,block), original(channels,block);
                                for (auto* param : plugin->getParameters())
                                    if (param != plugin->getBypassParameter() && param->isAutomatable())
                                        param->setValueNotifyingHost(rng.nextFloat());
                                for (int c = 0; c < channels; ++c) {
                                    double pink[3]{};
                                    for (int i = 0; i < block; ++i) {
                                        const double u = i / static_cast<double>(block);
                                        const double noise = rng.nextDouble() * 2 - 1;
                                        pink[0] = .99765 * pink[0] + noise * .0990460;
                                        pink[1] = .96300 * pink[1] + noise * .2965164;
                                        pink[2] = .57000 * pink[2] + noise * 1.0526913;
                                        const double tone = std::sin(i * MathConstants<double>::twoPi * (440 + c * 220) / rate);
                                        const double sweep = std::sin(MathConstants<double>::twoPi * .01 *
                                                      (std::exp(u * std::log(1000.0)) - 1.0) * block * 2000 / (rate * std::log(1000.0)));
                                        const double values[]{0, i == 0 ? (c == 0 ? .7 : -.5) : 0, noise, .2 * (pink[0] + pink[1] + pink[2] + noise * .1848), tone, sweep};
                                        input.setSample(c,i,static_cast<Sample>(values[signal]));
                                    }
                                }
                                original.makeCopyOf(input);
                                MidiBuffer midi;
                                if (bypass) plugin->processBlockBypassed(input,midi); else plugin->processBlock(input,midi);
                                for (int c = 0; c < channels; ++c)
                                    require(std::memcmp(input.getReadPointer(c),original.getReadPointer(c),
                                                        static_cast<size_t>(block) * sizeof(Sample)) == 0, "Samples modified");
                                samples += static_cast<uint64>(channels * block);
                                pump();
                            }
                        }
                    }
                }
            }
        }
    };
    run(float{});
    run(double{});
    MemoryBlock state;
    auto* master = plugin->getParameters()[1];
    master->setValueNotifyingHost(.73f);
    plugin->getStateInformation(state);
    master->setValueNotifyingHost(.17f);
    plugin->setStateInformation(state.getData(), static_cast<int>(state.getSize()));
    require(std::abs(master->getValue() - .73f) < .001f, "State restore failed");
    editor.reset();
    std::cout << "PASS State round-trip\nPASS " << samples << " samples bit-identical, null residual 0, latency 0\n";
    return 0;
} catch (const std::exception& e) {
    std::cerr << "FAIL " << e.what() << '\n';
    return 1;
}

