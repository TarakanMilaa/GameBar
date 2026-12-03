#pragma once
#include "cocos2d.h"

class Cocktail : public cocos2d::Sprite
{
public:
    static Cocktail* create();
    virtual bool init();
    virtual void update(float dt);
    bool isBad = false;

    void throwFromBartender(cocos2d::Vec2 handStartPos, float bartenderX);
    std::function<void()> onMissCallback = nullptr;
};