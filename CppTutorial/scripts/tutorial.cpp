#include "script.hpp"
#include <algorithm>
#include <string>
#include "variables.hpp"
#include "types.hpp"
#include "operators.hpp"
#include "conditionals.hpp"
#include "loops.hpp"
#include "functions.hpp"
#include "arrays.hpp"
#include "classes.hpp"
#include "encapsulation.hpp"
#include "inheritance.hpp"
#include "polymorphism.hpp"
#include "composition.hpp"
#include "events.hpp"

using namespace s2d;

class Tutorial : public Script {
    VariablesLesson lesson0;
    TypesLesson lesson1;
    OperatorsLesson lesson2;
    ConditionalsLesson lesson3;
    LoopsLesson lesson4;
    FunctionsLesson lesson5;
    ArraysLesson lesson6;
    ClassesLesson lesson7;
    EncapsulationLesson lesson8;
    InheritanceLesson lesson9;
    PolymorphismLesson lesson10;
    CompositionLesson lesson11;
    EventsLesson lesson12;
    const char* names[13] = {"Variables", "Types", "Operators", "Conditionals", "Loops", "Functions", "Arrays", "Classes", "Encapsulation", "Inheritance", "Polymorphism", "Composition", "Events"};
    const char* descriptions[13] = {"Store a value and change it.", "Different types represent different kinds of data.", "Operators calculate new values.", "Choose an action based on a condition.", "Repeat an instruction several times.", "A function accepts input and returns a result.", "An array stores multiple values of one type.", "A class describes objects with their own state.", "Private data changes through public methods.", "A derived class inherits members of its base.", "One interface can have different behaviours.", "An object can contain other objects.", "A button sends a signal to a connected function."};
    const char* examples[13] = {"int size = 30;\nsize = size + 10;", "int count = 3;\nfloat speed = 1.5f;\nbool moving = true;", "int result = 20;\nresult += 10;\nresult -= 10;", "if (green) {\n    distance += 20;\n}", "for (int i = 0; i < count; i++) {\n    total += 1;\n}", "int doubleValue(int n) {\n    return n * 2;\n}", "int heights[3] = {30, 60, 90};\nheights[0] += 10;", "class Ball {\npublic:\n    int size = 30;\n};\nBall first, second;", "class Battery {\n    int charge = 100;\npublic:\n    void use();\n    int getCharge();\n};", "class Vehicle {\npublic:\n    int position = 0;\n};\nclass Car : public Vehicle {};", "class Shape {\npublic:\n    virtual int step() = 0;\n};", "class Wheel {\npublic:\n    int turns = 0;\n};\nclass Car {\npublic:\n    Wheel wheel;\n};", "connect(button, \"pressed\", [this]() {\n    count++;\n});"};
    const char* actionsA[13] = {"Grow", "Toggle", "Add 10", "Change light", "More", "Increase input", "Next item", "Grow first", "Use battery", "Drive car", "Move circle", "Drive", "Send event"};
    const char* actionsB[13] = {"Reset", "Faster", "Subtract 10", "Move", "Fewer", "Reset", "Grow item", "Grow second", "Recharge", "Drive bus", "Move square", "Reset", "Reset"};
    int current = 0;
    Label* heading;
    Label* description;
    Label* code;
    Label* valueLabel;
    Button* actionA;
    Button* actionB;
    Panel* objects[12];
    float movingX = 0;

    float value() {
        switch (current) {
            case 0: return lesson0.value();
            case 1: return lesson1.value();
            case 2: return lesson2.value();
            case 3: return lesson3.value();
            case 4: return lesson4.value();
            case 5: return lesson5.value();
            case 6: return lesson6.value();
            case 7: return lesson7.value();
            case 8: return lesson8.value();
            case 9: return lesson9.value();
            case 10: return lesson10.value();
            case 11: return lesson11.value();
            case 12: return lesson12.value();
        }
        return 0;
    }

    void act(int action) {
        switch (current) {
            case 0: lesson0.act(action); break;
            case 1: lesson1.act(action); break;
            case 2: lesson2.act(action); break;
            case 3: lesson3.act(action); break;
            case 4: lesson4.act(action); break;
            case 5: lesson5.act(action); break;
            case 6: lesson6.act(action); break;
            case 7: lesson7.act(action); break;
            case 8: lesson8.act(action); break;
            case 9: lesson9.act(action); break;
            case 10: lesson10.act(action); break;
            case 11: lesson11.act(action); break;
            case 12: lesson12.act(action); break;
        }
        render();
    }

    void show(int index) {
        current = index;
        heading->text = std::to_string(index + 1) + ". " + names[index];
        description->text = descriptions[index];
        code->text = examples[index];
        actionA->text = actionsA[index];
        actionB->text = actionsB[index];
        render();
    }

    void object(int i, float x, float y, float w, float h, int r, int g, int b, float radius = 8) {
        auto p = objects[i];
        p->position.x = x;
        p->position.y = y;
        p->size.x = w;
        p->size.y = h;
        p->style.color = raylib::Color(r,g,b,255);
        p->style.cornerRadius = radius;
    }

    void render() {
        for (auto p : objects) p->position.x = -200;
        float v = value();
        valueLabel->text = "Value: " + std::to_string(v);
        float size = std::clamp(v, 10.0f, 150.0f);
        switch (current) {
            case 0:
                object(0, 620-size/2, 520-size/2, size, size, 58,157,230,size/2);
                break;
            case 1:
                object(0, 300+movingX, 500, 45,45,62,201,143,22);
                break;
            case 2:
                object(0, 650, 500, 4,60,235,242,250);
                object(1, v < 0 ? 650-std::min(-v*3,330.0f) : 650, 510, std::max(1.0f,std::min(std::abs(v)*3,330.0f)),40,58,157,230);
                break;
            case 3:
                object(0, 300, 455, 60,120,10,18,30);
                object(1, 310,465,40,40,lesson3.isGreen()?70:240,40,40,20);
                object(2, 310,525,40,40,40,lesson3.isGreen()?230:70,80,20);
                object(3, 400+std::min(v,550.0f), 540,70,35,58,157,230);
                break;
            case 4:
                for (int i=0;i<static_cast<int>(v);i++) object(i,300+(i%6)*115,450+(i/6)*75,45,45,62,201,143,22);
                break;
            case 5:
                object(0,300,465,std::min(lesson5.inputValue()*10.0f,650.0f),35,58,157,230);
                object(1,300,530,std::min(v*10,650.0f),35,62,201,143);
                break;
            case 6:
                for (int i=0;i<3;i++) {
                    float h=std::min(lesson6.item(i),150);
                    object(i,420+i*160,590-h,85,h,i==lesson6.selected()?248:58,i==lesson6.selected()?170:157,76);
                }
                break;
            case 7: {
                float second=std::min(lesson7.secondValue(),150);
                object(0,450-size/2,520-size/2,size,size,58,157,230,size/2);
                object(1,800-second/2,520-second/2,second,second,248,170,76,second/2);
                break;
            }
            case 8:
                object(0,350,475,600,90,10,18,30);
                object(1,365,490,std::max(1.0f,v*5.7f),60,62,201,143);
                break;
            case 9:
                object(0,300+std::min(v,600.0f),465,70,35,58,157,230);
                object(1,300+std::min(static_cast<float>(lesson9.busValue()),600.0f),540,120,40,248,170,76);
                break;
            case 10:
                object(0,300+std::min(v,650.0f),500,45,45,62,201,143,22);
                break;
            case 11: {
                float x=350+std::min(v*15,500.0f);
                object(0,x,480,130,65,58,157,230);
                object(1,x+15,530,40,40,10,18,30,20);
                object(2,x+80,530,40,40,10,18,30,20);
                break;
            }
            case 12:
                for (int i=0;i<std::min(static_cast<int>(v),12);i++) object(i,300+(i%6)*115,450+(i/6)*75,45,45,248,170,76,22);
                break;
        }
    }

public:
    void ready() override {
        heading=findNode<Label>("Heading");
        description=findNode<Label>("Description");
        code=findNode<Label>("Code");
        valueLabel=findNode<Label>("Value");
        actionA=findNode<Button>("ActionA");
        actionB=findNode<Button>("ActionB");
        for (int i=0;i<12;i++) objects[i]=findNode<Panel>("Object"+std::to_string(i));
        for (int i=0;i<13;i++) {
            auto nav=findNode<Button>("Nav"+std::to_string(i));
            connect(nav,"pressed",[this,i]() { show(i); });
        }
        connect(actionA,"pressed",[this]() { act(0); });
        connect(actionB,"pressed",[this]() { act(1); });
        show(0);
    }

    void process(float delta) override {
        if (current == 1 && lesson1.isMoving()) {
            movingX += value()*delta;
            if (movingX > 700) movingX = 0;
            render();
        }
    }
};

REGISTER_SCRIPT(Tutorial)
