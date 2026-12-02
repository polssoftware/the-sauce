#pragma once

namespace presetArt {
enum class Scene { none, chemical, water, kiss, vampire, owl, ghost, stocks, dance, money,
                   lightning, speaker, clock, spark, cassette, pulse, tag, glitter, waveform, record, finalMix };
struct Style { int accent; Scene scene; };
inline Style style(int preset) {
    switch (preset) {
        case 5: return {5, Scene::kiss};
        case 8: return {11, Scene::pulse};
        case 9: case 60: return {8, Scene::chemical};
        case 10: case 27: return {3, Scene::speaker};
        case 11: return {6, Scene::tag};
        case 12: return {0, Scene::spark};
        case 14: return {6, Scene::pulse};
        case 17: return {10, Scene::vampire};
        case 18: return {1, Scene::lightning};
        case 19: return {12, Scene::owl};
        case 20: return {8, Scene::lightning};
        case 23: return {1, Scene::ghost};
        case 24: return {9, Scene::water};
        case 25: return {11, Scene::cassette};
        case 28: return {2, Scene::none};
        case 29: return {11, Scene::none};
        case 32: return {10, Scene::stocks};
        case 33: case 40: return {0, Scene::glitter};
        case 38: return {7, Scene::cassette};
        case 39: return {5, Scene::clock};
        case 51: return {5, Scene::dance};
        case 52: return {9, Scene::speaker};
        case 36: return {2, Scene::waveform};
        case 31: return {3, Scene::record};
        case 65: return {4, Scene::money};
        case 69: return {0, Scene::finalMix};
        case 70: return {13, Scene::none};
        default: return {-1, Scene::none};
    }
}

inline void draw(Graphics& g, Scene scene, float seconds, Colour accent) {
    if (scene == Scene::none) return;
    const float t = std::fmod(seconds, 4.f);
    const float alpha = jlimit(0.f, 1.f, jmin(t * 5.f, (2.95f - t) * 2.4f));
    if (alpha <= 0.f) return;
    const float u = t / 2.95f;
    const auto white = Colour(0xfffff5dd);
    const auto red = Colour(0xfffa4260);
    auto ink = [&](Colour color, float strength = 1.f) { g.setColour(color.withAlpha(alpha * strength)); };
    auto line = [&](Point<float> a, Point<float> b, float width = 2.f) { g.drawLine({a,b},width); };
    auto dot = [&](Point<float> p, float radius) {
        g.fillEllipse(Rectangle<float>(radius * 2, radius * 2).withCentre(p));
    };
    auto stroke = [&](const Path& p, float width = 2.f) {
        g.strokePath(p, PathStrokeType(width, PathStrokeType::curved, PathStrokeType::rounded));
    };
    const float lane = 560.f + 210.f * std::sin(u * 2.7f - 1.2f);
    Graphics::ScopedSaveState save(g);
    g.reduceClipRegion(Rectangle<int>(290, 93, 530, 337));
    if (scene == Scene::chemical || scene == Scene::water) {
        const bool water = scene == Scene::water;
        for (int i = 0; i < (water ? 20 : 28); ++i) {
            const float age = std::fmod(t * (.36f + (i % 4) * .12f) + i * .271f, 1.f);
            const float x = 560.f + (i % 2 ? -1.f : 1.f) * (55.f + (i * 37 % 165))
                          + std::sin(age * 7.f + i) * (water ? 12.f : 30.f);
            const auto p = Point<float>(x, 402.f - age * 278.f);
            const float size = (3.f + (i * 17 % 14)) * (.68f + age * .45f);
            const auto color = water ? Colour(0xff49caff) : i % 3 == 0 ? Colour(0xffffd653) : Colour(0xffff541f);
            if (age > .86f) {
                for (int j = 0; j < 5; ++j) {
                    const float angle = j * 1.2566f;
                    ink(color, (1.f-age)*5.f);
                    dot(p + Point<float>(std::cos(angle),std::sin(angle)) * size * (1.f + (age-.86f)*7.f), 1.7f);
                }
            } else {
                const auto orb = Rectangle<float>(2*size,2*size).withCentre(p);
                ink(color, .18f); g.fillEllipse(orb);
                ink(color, .74f); g.drawEllipse(orb, 1.3f);
                ink(white,.85f); dot(p.translated(-size*.36f,-size*.47f), size*.16f);
            }
        }
    } else if (scene == Scene::kiss) {
        for (int i = 0; i < 4; ++i) {
            const auto p = Point<float>(360.f + i * 128.f + std::sin(t * 2 + i)*22, 345.f - u*132 + (i%2)*51);
            Path lips;
            lips.startNewSubPath(-23,0);
            lips.cubicTo(-11,-3,-9,-16,0,-8); lips.cubicTo(9,-16,11,-3,23,0);
            lips.cubicTo(13,5,10,13,0,13); lips.cubicTo(-10,13,-13,5,-23,0);
            lips.closeSubPath();
            const auto transform = AffineTransform::rotation((i % 2 ? .35f : -.28f)).translated(p.x,p.y);
            ink(red); g.fillPath(lips, transform);
            ink(Colour(0xff941838)); line(p.translated(-11,1),p.translated(11,1),2.5f);
            drawSpark(g,p.translated(19,-12),5.f,red,alpha*.9f);
        }
    } else if (scene == Scene::vampire) {
        const Point<float> c(lane,172.f + std::sin(t*2.f)*10.f);
        for (int i = 0; i < 24; ++i) {
            const float angle = i * 2.39996f;
            const float distance = 19.f + (i*31 % 110) * (.4f + u);
            ink(i%4 ? red : Colour(0xff9a0f37), .25f + (i%4)*.20f);
            dot(c + Point<float>(std::cos(angle)*distance,std::sin(angle)*distance*.8f + 29*u), 2.f + i%5);
        }
        ink(Colour(0xff491021));
        g.fillEllipse(Rectangle<float>(86,42).withCentre(c));
        ink(red); g.drawEllipse(Rectangle<float>(86,42).withCentre(c),2.f);
        for (float x : {-23.f, 23.f}) {
            Path fang;
            fang.startNewSubPath(c.x+x-8,c.y-10); fang.lineTo(c.x+x+8,c.y-10);
            fang.quadraticTo(c.x+x+6,c.y+12,c.x+x-2,c.y+23); fang.closeSubPath();
            ink(white); g.fillPath(fang);
        }
    } else if (scene == Scene::owl) {
        const Point<float> c(301.f + u*516.f, 169.f + std::sin(t*3.f)*19.f);
        const float flap = std::sin(t * 13.f) * 24.f;
        for (float side : {-1.f,1.f}) {
            Path wing;
            wing.startNewSubPath(c.x,c.y-5);
            wing.quadraticTo(c.x+side*30,c.y-37-flap,c.x+side*63,c.y-17-flap);
            wing.quadraticTo(c.x+side*42,c.y+18-flap*.4f,c.x+side*13,c.y+15);
            wing.closeSubPath(); ink(Colour(0xff403126)); g.fillPath(wing); ink(accent); stroke(wing,1.4f);
        }
        ink(Colour(0xff5d4431)); g.fillEllipse(Rectangle<float>(39,49).withCentre(c));
        for (float side : {-1.f,1.f}) {
            Path ear; ear.addTriangle(c.x+side*5,c.y-12,c.x+side*19,c.y-26,c.x+side*18,c.y-7);
            g.fillPath(ear);
            ink(white); dot(c.translated(side*8,-6),6.8f);
            ink(Colour(0xff261818)); dot(c.translated(side*8,-6),2.8f);
            ink(Colour(0xff5d4431));
        }
        Path beak; beak.addTriangle(c.x-4,c.y+1,c.x+4,c.y+1,c.x,c.y+10); ink(accent); g.fillPath(beak);
    } else if (scene == Scene::ghost) {
        const Point<float> c(323.f + u*465.f, 230.f + std::sin(t*3.f)*48.f);
        for (int i = 3; i >= 0; --i) {
            const auto p = c.translated(-i*17.f,i*7.f);
            Path ghost;
            ghost.startNewSubPath(p.x-27,p.y+19); ghost.lineTo(p.x-27,p.y-5);
            ghost.cubicTo(p.x-27,p.y-43,p.x+27,p.y-43,p.x+27,p.y-5);
            ghost.lineTo(p.x+27,p.y+20);
            ghost.cubicTo(p.x+10,p.y+6,p.x+8,p.y+39,p.x-4,p.y+22);
            ghost.cubicTo(p.x-12,p.y+10,p.x-20,p.y+34,p.x-27,p.y+19);
            ghost.closeSubPath(); ink(Colour(0xffd6caff), i==0 ? .81f : .13f); g.fillPath(ghost);
        }
        ink(Colour(0xff382956),.93f);
        dot(c.translated(-9,-12),3.4f); dot(c.translated(9,-12),3.4f); dot(c.translated(0,1),4.1f);
    } else if (scene == Scene::stocks) {
        const Rectangle<float> chart(445,211,231,113);
        ink(Colour(0xff1c1320),.89f); g.fillRoundedRectangle(chart,9);
        ink(red,.42f); g.drawRoundedRectangle(chart,9,1.f);
        for (int i=1;i<5;++i) { ink(white,.13f); line({455.f,211.f+i*20},{666.f,211.f+i*20},1); }
        const Point<float> points[]{{460,231},{484,239},{510,230},{539,257},{568,245},{596,279},{619,267},{657,305}};
        ink(red);
        for (int i=0;i<7;++i) {
            const float portion = jlimit(0.f,1.f,u*9.f-i);
            if (portion > 0) line(points[i],points[i]+(points[i+1]-points[i])*portion,3.2f);
        }
        if (u > .72f) { line({657,305},{640,304},3); line({657,305},{655,289},3); }
    } else if (scene == Scene::dance) {
        const bool griddy = std::fmod(seconds,8.f) >= 4.f;
        const float beat = t * 13.f;
        const float swing = std::sin(beat);
        const Point<float> head(560.f+(u-.5f)*240.f, 188.f-std::abs(swing)*16.f);
        const auto shoulder = head.translated(0,24), hips = shoulder.translated(griddy?7.f:-4.f,44);
        ink(Colour(0xffef8cfb),.32f); dot(head.translated(0,21),58.f);
        ink(white); g.drawEllipse(Rectangle<float>(27,27).withCentre(head),3.1f);
        line(head.translated(0,13),hips,4);
        for (float side : {-1.f,1.f}) {
            const auto knee = hips.translated(side*17 + swing*15,23-std::abs(swing)*12);
            line(hips,knee,3.6f);
            line(knee,knee.translated(side*9-swing*10,22+side*swing*10),3.6f);
            const float extension = griddy ? 18.f : 29.f + swing*14.f;
            const auto elbow = shoulder.translated(side*extension, griddy ? 9.f+side*swing*13 : 7.f);
            line(shoulder,elbow,3.6f);
            const auto hand = griddy ? head.translated(side*12,2.f+side*swing*12)
                                     : elbow.translated(side*(side>0 ? 24.f : -8.f), -14.f-swing*10);
            line(elbow,hand,3.6f);
        }
    } else if (scene == Scene::money) {
        const float split = jmax(0.f,u-.27f)*109.f;
        for (float side : {-1.f,1.f}) {
            const Point<float> c(560.f+side*split,250.f+split*.38f);
            Path half;
            half.startNewSubPath(0,-26); half.lineTo(side*72,-26); half.lineTo(side*72,26);
            half.lineTo(0,26); half.lineTo(4,17); half.lineTo(-4,9); half.lineTo(4,1);
            half.lineTo(-4,-7); half.lineTo(4,-17); half.closeSubPath();
            const auto transform=AffineTransform::rotation(side*split*.009f).translated(c.x,c.y);
            ink(Colour(0xff287a57)); g.fillPath(half,transform);
            ink(Colour(0xffa5ffb8)); g.strokePath(half,PathStrokeType(1.8f),transform);
            g.setFont(Font(FontOptions(22.f,Font::bold)));
            g.drawText("$",Rectangle<float>(22,27).withCentre(c.translated(side*30,0)),Justification::centred);
        }
        for (int i=0;i<8 && split>0;++i) {
            ink(accent,.8f); dot({560.f+std::sin(i*1.9f)*split,(220.f+i*7)+split*.45f},1.5f+i%3);
        }
    } else if (scene == Scene::waveform) {
        const Point<float> center(560.f, 249.f);
        for (int i=0;i<25;++i) {
            const float x = center.x + (i - 12)*7.f;
            const float window = std::sin(i * MathConstants<float>::pi / 24.f);
            const float amplitude = 5.f + 42.f * window * std::abs(std::sin(i*.93f-t*9.f));
            ink(i%4 == 0 ? white : accent, .86f);
            line({x,center.y-amplitude},{x,center.y+amplitude},3.2f);
        }
    } else if (scene == Scene::record || scene == Scene::finalMix) {
        const Point<float> center(560.f, 247.f);
        ink(Colour(0xff201b29),.85f);
        g.fillEllipse(Rectangle<float>(96,96).withCentre(center));
        ink(accent); g.drawEllipse(Rectangle<float>(96,96).withCentre(center),2);
        if (scene == Scene::record) {
            ink(red, .54f + .46f * std::abs(std::sin(t * 7.f)));
            dot(center,16.f);
        } else {
            const auto middle=center.translated(-7,14);
            ink(white); line(center.translated(-23,-3),middle,4);
            line(middle, middle + Point<float>(31,-34) * jlimit(0.f,1.f,u*2.f),4);
            drawSpark(g,center.translated(32,-29),11.f,accent,alpha);
        }
    } else if (scene == Scene::lightning) {
        for (int i=0;i<3;++i) {
            Path bolt;
            const float x=352.f+i*194.f;
            bolt.startNewSubPath(x,116); bolt.lineTo(x-19,176); bolt.lineTo(x+18,190);
            bolt.lineTo(x-4,228); bolt.lineTo(x+33,255);
            ink(accent,.15f); stroke(bolt,13);
            ink(white,.28f+.64f*std::abs(std::sin(t*12.f+i))); stroke(bolt,2.2f);
        }
    } else if (scene == Scene::speaker || scene == Scene::pulse || scene == Scene::clock) {
        const Point<float> c(lane,245);
        const float pulse = .5f + .5f*std::sin(t*16);
        for (int i=0;i<4;++i) {
            const float radius=22.f+i*16+(scene==Scene::clock?0.f:pulse*10.f);
            ink(accent,.7f-i*.13f);
            g.drawEllipse(Rectangle<float>(radius*2,radius*2).withCentre(c),2);
        }
        ink(white);
        if (scene==Scene::clock) {
            line(c,c.translated(std::sin(t*7)*38,-std::cos(t*7)*38),2.5f);
            line(c,c.translated(std::sin(t)*19,-std::cos(t)*19),3.f);
        } else dot(c,5.f+pulse*7.f);
    } else if (scene == Scene::cassette || scene == Scene::tag) {
        const auto box=Rectangle<float>(125,58).withCentre({lane,241.f});
        ink(Colour(0xff201b29),.94f); g.fillRoundedRectangle(box,9);
        ink(accent); g.drawRoundedRectangle(box,9,1.7f);
        for(float x : {-28.f,28.f}) {
            const auto c=box.getCentre().translated(x,0);
            if (scene==Scene::cassette) {
                g.drawEllipse(Rectangle<float>(25,25).withCentre(c),2);
                line(c,c.translated(std::sin(t*14)*10,std::cos(t*14)*10),2);
            } else for(int i=0;i<6;++i) line(c.translated(i*5-13,-12),c.translated(i*5-13,12),i%2 ? 1.f:2.f);
        }
    } else {
        for(int i=0;i<20;++i) {
            const auto point=Point<float>(318.f+(i*97%490),135.f+(i*51%211)-u*24);
            const float pulse=.5f+.5f*std::sin(t*6+i);
            drawSpark(g,point,2.f+pulse*(scene==Scene::glitter?13.f:8.f),accent,alpha*pulse);
        }
    }
}
}

