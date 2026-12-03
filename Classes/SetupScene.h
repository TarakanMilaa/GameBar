#ifndef SETUPSCENE_H
#define SETUPSCENE_H

#include "cocos2d.h"
#include "ui/CocosGUI.h" 

class SetupScene : public cocos2d::Layer
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init();

    void onSpeedCheckboxClick(cocos2d::Ref* sender, cocos2d::ui::CheckBox::EventType type);

    void menuStartCallback(cocos2d::Ref* pSender);
    void menuBackCallback(cocos2d::Ref* pSender);

    CREATE_FUNC(SetupScene);

private:
    cocos2d::ui::TextField* _nameInput; 
    cocos2d::ui::CheckBox* _speed1;    
    cocos2d::ui::CheckBox* _speed2;    
    cocos2d::ui::CheckBox* _speed3;   
    int _selectedSpeed;               
};

#endif
