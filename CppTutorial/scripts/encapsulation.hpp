#pragma once

class EncapsulationLesson {
    class Battery {
        int charge = 100;
    public:
        void use() { if (charge >= 10) charge -= 10; }
        void recharge() { charge = 100; }
        int getCharge() { return charge; }
    };
    Battery battery;
public:
    void act(int action);
    float value();
    
};
