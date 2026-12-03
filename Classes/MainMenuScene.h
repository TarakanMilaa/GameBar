#ifndef MAINMENUSCENE_H
#define MAINMENUSCENE_H

#include "cocos2d.h"

class MainMenuScene : public cocos2d::Layer
{
public:
    static cocos2d::Scene* createScene(); 
    virtual bool init();

    void menuPlayCallback(cocos2d::Ref* pSender);
    void menuRulesCallback(cocos2d::Ref* pSender);
    void menuExitCallback(cocos2d::Ref* pSender);
    void menuStatsCallback(cocos2d::Ref* pSender); 

    CREATE_FUNC(MainMenuScene);
};

#endif