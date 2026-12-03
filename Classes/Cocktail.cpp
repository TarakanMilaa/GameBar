#include "Cocktail.h"
#include "GameScene.h"

USING_NS_CC;
using namespace std;

Cocktail* Cocktail::create()
{
    Cocktail* pRet = new(std::nothrow) Cocktail();
    if (pRet && pRet->init())
    {
        pRet->autorelease();
        return pRet;
    }
    delete pRet;
    return nullptr;
}

bool Cocktail::init()
{
    auto cache = SpriteFrameCache::getInstance();
    cache->addSpriteFramesWithFile("cocktail.plist");
    cache->addSpriteFramesWithFile("poison.plist");
    cache->addSpriteFramesWithFile("health.plist");

   
    int currentLives = 3; // кількість життів

    auto runningScene = Director::getInstance()->getRunningScene();
    if (runningScene)
    {
        for (auto child : runningScene->getChildren())
        {
            auto gameScene = dynamic_cast<GameScene*>(child);
            if (gameScene)
            {
                currentLives = gameScene->getLives();
                break;
            }
        }
    }

    
    int typeChance = cocos2d::random(0, 9); 
    int tagToSet = TAG_GOOD_COCKTAIL; 
    std::string frameName; 

    if (typeChance == 9 && currentLives < 3)
    {
        isBad = true; // щоб не зараховувалася мінус серце коли його пропустити
        tagToSet = TAG_HEAL_COCKTAIL;
        frameName = "health.png";
    }
    else if (typeChance == 7 || typeChance == 8)
    {
        isBad = true; 
        tagToSet = TAG_BAD_COCKTAIL;
        int randomIndex = cocos2d::random(1, 3);
        frameName = StringUtils::format("poison%d.png", randomIndex);
    }
    else
    {
        isBad = false;
        tagToSet = TAG_GOOD_COCKTAIL;
        int randomIndex = cocos2d::random(1, 10);
        frameName = StringUtils::format("cocktail%d.png", randomIndex);
    }

    if (!Sprite::initWithSpriteFrameName(frameName))
    {
        return false;
    }

    Size bodySize = Size(this->getContentSize().width * 0.06f, this->getContentSize().height * 0.12f);
    auto physics_cocktail = PhysicsBody::createBox(bodySize, PhysicsMaterial(0.0f, 1.0f, 0.0f));
    physics_cocktail->setDynamic(false);
    physics_cocktail->setCategoryBitmask(0x1);
    physics_cocktail->setCollisionBitmask(0x1);
    physics_cocktail->setContactTestBitmask(true);
    this->setPhysicsBody(physics_cocktail);

    this->setTag(tagToSet);
    this->scheduleUpdate();

    return true;
}

void Cocktail::throwFromBartender(Vec2 handStartPos, float bartenderX)
{
    this->setPosition(handStartPos);

    auto liftWithHands = MoveBy::create(0.3f, Vec2(0, 45));

    // швидкість кидка
    auto launch = CallFunc::create([this, bartenderX]() {
        auto visibleSize = Director::getInstance()->getVisibleSize();

        float margin = 100.0f; 
        float noDropRadius = 200.0f;
        float targetX = 0.0f;

        do {
            targetX = cocos2d::random(margin, visibleSize.width - margin);
        } while (abs(targetX - bartenderX) < noDropRadius);

        float vy = cocos2d::random(150.0f, 230.0f);


        float g = 98.0f; 
        float startY = this->getPositionY();
        float flightTime = (vy + sqrt(vy * vy + 2.0f * g * startY)) / g;
        
        float vx = (targetX - this->getPositionX()) / flightTime;

        this->getPhysicsBody()->setDynamic(true);
        this->getPhysicsBody()->setVelocity(Vec2(vx, vy));
        this->getPhysicsBody()->applyTorque((vx > 0) ? -2000 : 2000);
        });

    auto seq = Sequence::create(liftWithHands, launch, nullptr);
    this->runAction(seq);
}

void Cocktail::update(float dt)
{
    if (this->getPositionY() < -100.0f)
    {
        if (!isBad && onMissCallback)
        {
            auto callback = onMissCallback;
            onMissCallback = nullptr;
            callback();
        }
        this->removeFromParentAndCleanup(true);
    }
}