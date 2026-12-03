#include "MainMenuScene.h"
#include "SetupScene.h"
#include "RulesScene.h"
#include "StatsScene.h"
USING_NS_CC;

Scene* MainMenuScene::createScene()
{
    auto scene = Scene::create();
    auto layer = MainMenuScene::create();
    scene->addChild(layer);
    return scene;
}

bool MainMenuScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    Size size = Director::getInstance()->getWinSize();

    auto background = Sprite::create("MainMenu.png");
    background->setPosition(Vec2(size.width / 2, size.height / 2));
    this->addChild(background);

    float boardX = size.width * 0.69f;

    // Кнопка грати
    auto normalPlay = Sprite::create("PlayButton.png");
    auto selectedPlay = Sprite::create("PlayButton.png");
    selectedPlay->setColor(Color3B(150, 150, 150)); 
    auto playItem = MenuItemSprite::create(normalPlay, selectedPlay, CC_CALLBACK_1(MainMenuScene::menuPlayCallback, this));
    playItem->setScale(0.5f);
    playItem->setPosition(Vec2(boardX, size.height * 0.65f));

    // Кнопка правила
    auto normalRules = Sprite::create("RegulationsButton.png");
    auto selectedRules = Sprite::create("RegulationsButton.png");
    selectedRules->setColor(Color3B(150, 150, 150));
    auto rulesItem = MenuItemSprite::create(normalRules, selectedRules, CC_CALLBACK_1(MainMenuScene::menuRulesCallback, this));
    rulesItem->setScale(0.5f);
    rulesItem->setPosition(Vec2(boardX, size.height * 0.5f));

    // Кнопка вихід
    auto normalExit = Sprite::create("ExitButton.png");
    auto selectedExit = Sprite::create("ExitButton.png");
    selectedExit->setColor(Color3B(150, 150, 150));
    auto exitItem = MenuItemSprite::create(normalExit, selectedExit, CC_CALLBACK_1(MainMenuScene::menuExitCallback, this));
    exitItem->setScale(0.5f);
    exitItem->setPosition(Vec2(size.width - 250, 100));

    // Кнопка статистика
    auto normalStats = Sprite::create("StatButton.png");
    auto selectedStats = Sprite::create("StatButton.png");
    selectedStats->setColor(Color3B(150, 150, 150)); 
    auto statsItem = MenuItemSprite::create(normalStats, selectedStats, CC_CALLBACK_1(MainMenuScene::menuStatsCallback, this));
    statsItem->setScale(0.13f);
    statsItem->setPosition(Vec2(170, 160));

    auto menu = Menu::create(playItem, rulesItem, exitItem, statsItem, NULL);
    menu->setPosition(Vec2(0, 0)); 
    this->addChild(menu, 1);

    return true;
}

// Грати
void MainMenuScene::menuPlayCallback(Ref* pSender) 
{
    auto scene = SetupScene::createScene(); 
    Director::getInstance()->replaceScene(scene); 
}

// Правила
void MainMenuScene::menuRulesCallback(Ref* pSender) 
{
    auto scene = RulesScene::createScene();
    Director::getInstance()->replaceScene(scene);
}

// Вихід
void MainMenuScene::menuExitCallback(Ref* pSender) 
{
    Director::getInstance()->end();
}

// Статистика
void MainMenuScene::menuStatsCallback(Ref* pSender) 
{
    auto scene = StatsScene::createScene();
    Director::getInstance()->replaceScene(scene);
}