#pragma once
#include "cocos2d.h"

class Bartender : public cocos2d::Sprite
{
public:
    static Bartender* create();
    virtual bool init();

    cocos2d::SpriteFrame* idleFrame = nullptr;

    cocos2d::Vector<cocos2d::SpriteFrame*> getAnimation(const char* format, int count);

    void throwCocktail(float dt);

    std::function<void(cocos2d::Vec2)> onThrowCallback = nullptr;

private:
    cocos2d::Animation* throwAnimation = nullptr;
};