#pragma once
#include "cocos2d.h"

class Waiter : public cocos2d::Sprite
{
public:
    static Waiter* create();
    virtual bool init();
    virtual void update(float dt);

    cocos2d::Vector<cocos2d::SpriteFrame*> getAnimation(const char* format, int count);

    void onKeyPressed(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event);
    void onKeyReleased(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event);

private:
    bool go_l = false; 
    bool go_r = false;
    bool isWalking = false; 

    cocos2d::Size size; 
    cocos2d::Animation* walkAnimation = nullptr; 
    std::string idleFrameName; 
};