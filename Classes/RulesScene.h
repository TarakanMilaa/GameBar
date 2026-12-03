#pragma once
#ifndef RULESSCENE_H
#define RULESSCENE_H

#include "cocos2d.h"

class RulesScene : public cocos2d::Layer
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init(); 
    void menuBackCallback(cocos2d::Ref* pSender); 

    CREATE_FUNC(RulesScene); 
};

#endif 