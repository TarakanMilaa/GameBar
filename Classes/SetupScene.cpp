#include "SetupScene.h"
#include "MainMenuScene.h"
#include "GameScene.h" 

using namespace std;

USING_NS_CC;

Scene* SetupScene::createScene()
{
    auto scene = Scene::create();
    auto layer = SetupScene::create();
    scene->addChild(layer);
    return scene;
}

bool SetupScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    Size size = Director::getInstance()->getWinSize();
    _selectedSpeed = 1; // рівень 1 за замовчуванням 

    auto background = Sprite::create("SetupBG.png");
    background->setPosition(Vec2(size.width / 2, size.height / 2));
    this->addChild(background);

    float boardCenterX = size.width / 2 + 100; 

    // Для імені інпут
    auto namePrompt = Sprite::create("InputName.png"); 
    namePrompt->setScale(1.0f);
    namePrompt->setPosition(Vec2(boardCenterX, size.height - 180));
    this->addChild(namePrompt, 2);

    auto inputFrame = Sprite::create("FrameText.png");
    inputFrame->setScale(0.2f);
    inputFrame->setPosition(Vec2(boardCenterX, size.height - 260));
    this->addChild(inputFrame, 1);

    // Поле введення
    _nameInput = ui::TextField::create(u8"Введіть ім'я...", "arial", 28); 
    _nameInput->setPosition(Vec2(boardCenterX, size.height - 260));
    _nameInput->setMaxLengthEnabled(true); 
    _nameInput->setMaxLength(12); 
    _nameInput->setPlaceHolderColor(Color3B(200, 200, 200)); 
    _nameInput->setTextColor(Color4B(255, 215, 0, 255)); 
    _nameInput->setTouchEnabled(true); 
    _nameInput->setCursorEnabled(true); 
    this->addChild(_nameInput, 10);

    float checkboxesY = size.height - 500;

    // Обрати складність
    auto speedPrompt = Sprite::create("InputLvl.png");
    speedPrompt->setScale(1.0f); 
    speedPrompt->setPosition(Vec2(boardCenterX, checkboxesY + 90));
    this->addChild(speedPrompt, 2);

    auto createSpeedCheckbox = [&]() {
        return ui::CheckBox::create("check_box_normal.png", "check_box_normal_press.png", "check_box_active.png",
            "check_box_normal_disable.png", "check_box_active_disable.png");
        };

    // Чекбокс 1
    _speed1 = createSpeedCheckbox(); 
    _speed1->setScale(0.15f);
    _speed1->setPosition(Vec2(boardCenterX - 180, checkboxesY)); 
    _speed1->setSelected(true); 
    _speed1->addEventListener(CC_CALLBACK_2(SetupScene::onSpeedCheckboxClick, this)); 
    this->addChild(_speed1);
 
    auto speed1Sprite = Sprite::create("LvlOne.png");
    speed1Sprite->setScale(0.4f); 
    speed1Sprite->setPosition(Vec2(boardCenterX - 180, checkboxesY - 60));
    this->addChild(speed1Sprite);

    // Чекбокс 2
    _speed2 = createSpeedCheckbox();
    _speed2->setScale(0.15f);
    _speed2->setPosition(Vec2(boardCenterX, checkboxesY)); 
    _speed2->addEventListener(CC_CALLBACK_2(SetupScene::onSpeedCheckboxClick, this)); 
    this->addChild(_speed2);

    auto speed2Sprite = Sprite::create("LvlTwo.png");
    speed2Sprite->setScale(0.4f); 
    speed2Sprite->setPosition(Vec2(boardCenterX, checkboxesY - 60));
    this->addChild(speed2Sprite);

    // Чекбокс 3
    _speed3 = createSpeedCheckbox();
    _speed3->setScale(0.15f);
    _speed3->setPosition(Vec2(boardCenterX + 180, checkboxesY)); 
    _speed3->addEventListener(CC_CALLBACK_2(SetupScene::onSpeedCheckboxClick, this)); 
    this->addChild(_speed3);

    auto speed3Sprite = Sprite::create("LvlThree.png");
    speed3Sprite->setScale(0.4f); 
    speed3Sprite->setPosition(Vec2(boardCenterX + 180, checkboxesY - 60));
    this->addChild(speed3Sprite);

    // Старт кнопка
    auto normalStart = Sprite::create("StartButton.png");
    auto selectedStart = Sprite::create("StartButton.png"); 
    selectedStart->setColor(Color3B(150, 150, 150)); 
    auto startItem = MenuItemSprite::create(normalStart, selectedStart, CC_CALLBACK_1(SetupScene::menuStartCallback, this));
    startItem->setScale(0.5f);
    startItem->setPosition(Vec2(boardCenterX, checkboxesY - 150));

    // Назад кнопка
    auto normalBack = Sprite::create("BackButton.png"); 
    auto selectedBack = Sprite::create("BackButton.png"); 
    selectedBack->setColor(Color3B(150, 150, 150)); 
    auto backItem = MenuItemSprite::create(normalBack, selectedBack, CC_CALLBACK_1(SetupScene::menuBackCallback, this));
    backItem->setScale(0.35f);
    backItem->setPosition(Vec2(size.width - 150, 90));

    auto menu = Menu::create(startItem, backItem, NULL);
    menu->setPosition(Vec2(0, 0)); 
    this->addChild(menu, 10);

    return true;
}
// Клік на чекбокс
void SetupScene::onSpeedCheckboxClick(Ref* sender, ui::CheckBox::EventType type)
{
    if (type == ui::CheckBox::EventType::SELECTED) 
    {
        _speed1->setSelected(false);
        _speed2->setSelected(false);
        _speed3->setSelected(false);

        auto clicked = (ui::CheckBox*)sender; // на який клік чекбокс
        clicked->setSelected(true); 

        if (clicked == _speed1) _selectedSpeed = 1;
        else if (clicked == _speed2) _selectedSpeed = 2;
        else if (clicked == _speed3) _selectedSpeed = 3;
    }
    else if (type == ui::CheckBox::EventType::UNSELECTED)
    {
        auto clicked = (ui::CheckBox*)sender; 
        clicked->setSelected(true); 
    }
}

// Клік на старт
void SetupScene::menuStartCallback(Ref* pSender)
{
    string playerName = _nameInput->getString(); 
    if (playerName.empty()) { 
        playerName = u8"Гість"; 
    }

    UserDefault::getInstance()->setStringForKey("PlayerName", playerName); 
    UserDefault::getInstance()->setIntegerForKey("GameSpeed", _selectedSpeed); 
    UserDefault::getInstance()->flush(); 

    auto scene = GameScene::createScene(); 
    Director::getInstance()->replaceScene(scene); 
}

// Клік назад
void SetupScene::menuBackCallback(Ref* pSender)
{
    auto scene = MainMenuScene::createScene(); 
    Director::getInstance()->replaceScene(scene); 
}