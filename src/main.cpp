#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <fmt/format.h>
#include <set>
#include <utility>
#include <cmath>
#include <string>
#include <algorithm>
#include <cctype>
#include <random>

using namespace geode::prelude;

struct DecoBlueprint {
    int baseBlockID = 211;
    int innerDetailID = 467;
    int edgeDecoID = 503;
    int cornerDecoID = 1764;
    int airDecoID = 1888;

    float detailDensity = 0.65f;
    float airDecoChance = 0.20f;
    bool addGlow = true;
    bool spinDetails = false;
    bool heavyCore = false;
    bool cleanOutline = false;
    int seed = 1337;

    // Color Channels (1 = Base, 2 = Primary Glow/Accent, 3 = Secondary Highlight)
    bool updateColors = false;
    ccColor3B col1 = {15, 15, 30};
    ccColor3B col2 = {0, 220, 255};
    ccColor3B col3 = {255, 255, 255};
};

class BuiltInAIPopup : public Popup<EditorUI*> {
protected:
    EditorUI* m_editorUI = nullptr;
    TextInput* m_promptInput = nullptr;
    CCLabelBMFont* m_feedbackLabel = nullptr;

    DecoBlueprint understandPrompt(std::string rawPrompt) {
        DecoBlueprint bp;

        std::transform(rawPrompt.begin(), rawPrompt.end(), rawPrompt.begin(),
            [](unsigned char c) { return std::tolower(c); });

        bp.seed = static_cast<int>(std::hash<std::string>{}(rawPrompt));

        auto hasWord = [&](const std::string& word) {
            return rawPrompt.find(word) != std::string::npos;
        };

        // --- 1. Theme & Structure Understanding ---
        if (hasWord("tech") || hasWord("cyber") || hasWord("sci-fi") || hasWord("robot") || hasWord("future")) {
            bp.baseBlockID = 916;
            bp.innerDetailID = 917;
            bp.edgeDecoID = 503;
            bp.cornerDecoID = 1764;
            bp.spinDetails = true;
            bp.updateColors = true;
            bp.col1 = {10, 20, 35};
            bp.col2 = {0, 255, 220};
            bp.col3 = {120, 180, 255};
        }
        else if (hasWord("modern") || hasWord("clean") || hasWord("minimal") || hasWord("flat")) {
            bp.baseBlockID = 211;
            bp.innerDetailID = 211;
            bp.edgeDecoID = 506;
            bp.cornerDecoID = 506;
            bp.addGlow = false;
            bp.cleanOutline = true;
            bp.detailDensity = 0.20f;
            bp.updateColors = true;
            bp.col1 = {240, 240, 245};
            bp.col2 = {40, 40, 55};
            bp.col3 = {255, 100, 130};
        }
        else if (hasWord("core") || hasWord("hell") || hasWord("dense") || hasWord("complex") || hasWord("factory")) {
            bp.baseBlockID = 211;
            bp.innerDetailID = 740;
            bp.edgeDecoID = 503;
            bp.cornerDecoID = 1888;
            bp.heavyCore = true;
            bp.detailDensity = 0.95f;
            bp.spinDetails = true;
            bp.updateColors = true;
            bp.col1 = {35, 10, 10};
            bp.col2 = {255, 60, 20};
            bp.col3 = {255, 190, 40};
        }
        else if (hasWord("neon") || hasWord("glow") || hasWord("bright") || hasWord("laser")) {
            bp.baseBlockID = 211;
            bp.innerDetailID = 467;
            bp.edgeDecoID = 503;
            bp.cornerDecoID = 1888;
            bp.addGlow = true;
            bp.detailDensity = 0.75f;
            bp.updateColors = true;
            bp.col1 = {15, 10, 30};
            bp.col2 = {220, 40, 255};
            bp.col3 = {0, 240, 255};
        }

        // --- 2. Color Word Understanding ---
        if (hasWord("red") || hasWord("lava") || hasWord("blood") || hasWord("fire")) {
            bp.updateColors = true;
            bp.col1 = {35, 8, 8};
            bp.col2 = {255, 35, 35};
            bp.col3 = {255, 150, 40};
        }
        else if (hasWord("orange") || hasWord("sunset") || hasWord("solar") || hasWord("gold")) {
            bp.updateColors = true;
            bp.col1 = {35, 20, 5};
            bp.col2 = {255, 140, 0};
            bp.col3 = {255, 230, 90};
        }
        else if (hasWord("green") || hasWord("toxic") || hasWord("acid") || hasWord("nature") || hasWord("forest")) {
            bp.updateColors = true;
            bp.col1 = {10, 30, 15};
            bp.col2 = {40, 255, 90};
            bp.col3 = {180, 255, 120};
        }
        else if (hasWord("blue") || hasWord("ice") || hasWord("ocean") || hasWord("water")) {
            bp.updateColors = true;
            bp.col1 = {10, 20, 45};
            bp.col2 = {40, 150, 255};
            bp.col3 = {160, 235, 255};
        }
        else if (hasWord("purple") || hasWord("violet") || hasWord("galaxy") || hasWord("space")) {
            bp.updateColors = true;
            bp.col1 = {22, 10, 40};
            bp.col2 = {175, 50, 255};
            bp.col3 = {255, 130, 240};
        }
        else if (hasWord("pink") || hasWord("pastel") || hasWord("sakura")) {
            bp.updateColors = true;
            bp.col1 = {40, 18, 32};
            bp.col2 = {255, 110, 190};
            bp.col3 = {255, 210, 235};
        }

        // --- 3. Density & Feature Modifiers ---
        if (hasWord("heavy") || hasWord("max") || hasWord("detailed") || hasWord("lots")) {
            bp.detailDensity = std::min(1.0f, bp.detailDensity + 0.35f);
            bp.heavyCore = true;
        }
        if (hasWord("light") || hasWord("simple") || hasWord("empty")) {
            bp.detailDensity = std::max(0.15f, bp.detailDensity - 0.35f);
            bp.heavyCore = false;
        }
        if (hasWord("no glow") || hasWord("glowless")) {
            bp.addGlow = false;
        }
        if (hasWord("extra glow") || hasWord("shiny")) {
            bp.addGlow = true;
        }
        if (hasWord("air") || hasWord("floating") || hasWord("sky") || hasWord("background")) {
            bp.airDecoChance = 0.50f;
        }

        return bp;
    }

    bool setup(EditorUI* editorUI) override {
        m_editorUI = editorUI;
        this->setTitle("Built-In AI Decorator");

        auto winSize = m_mainLayer->getContentSize();

        m_promptInput = TextInput::create(295.f, "e.g. purple cyber core with air deco");
        m_promptInput->setPosition({winSize.width / 2, winSize.height - 65.f});
        m_promptInput->setMaxCharCount(160);
        m_mainLayer->addChild(m_promptInput);

        auto genSpr = ButtonSprite::create("Build Deco", 140, true, "bigFont.fnt", "GJ_button_01.png", 30.f, 0.6f);
        auto genBtn = CCMenuItemSpriteExtra::create(genSpr, this, menu_selector(BuiltInAIPopup::onBuildDeco));

        auto menu = CCMenu::create();
        menu->setPosition({winSize.width / 2, winSize.height - 110.f});
        menu->addChild(genBtn);
        m_mainLayer->addChild(menu);

        m_feedbackLabel = CCLabelBMFont::create("Understands themes, colors, density, glow & air deco", "goldFont.fnt");
        m_feedbackLabel->setScale(0.42f);
        m_feedbackLabel->setPosition({winSize.width / 2, 30.f});
        m_mainLayer->addChild(m_feedbackLabel);

        return true;
    }

    void applyColorsToLevel(const DecoBlueprint& bp) {
        if (!bp.updateColors) return;
        auto effectMgr = m_editorUI->m_editorLayer->m_levelSettings->m_effectManager;
        if (!effectMgr) return;

        auto setChannel = [&](int id, ccColor3B col, bool blending) {
            if (auto action = effectMgr->getColorAction(id)) {
                action->m_fromColor = col;
                action->m_toColor = col;
                action->m_blending = blending;
            }
        };

        setChannel(1, bp.col1, false); // Solid Base
        setChannel(2, bp.col2, bp.addGlow); // Primary Glow / Accent
        setChannel(3, bp.col3, bp.addGlow); // Secondary Highlight
    }

    void onBuildDeco(CCObject*) {
        auto selected = m_editorUI->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            m_feedbackLabel->setString("Select layout blocks first!");
            return;
        }

        std::string prompt = m_promptInput->getString();
        if (prompt.empty()) prompt = "neon glow";

        DecoBlueprint bp = this->understandPrompt(prompt);
        this->applyColorsToLevel(bp);

        std::mt19937 rng(bp.seed);
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);

        std::set<std::pair<int, int>> grid;
        for (auto* obj : CCArrayExt<GameObject*>(selected)) {
            int gx = static_cast<int>(std::round(obj->getPositionX() / 30.0f));
            int gy = static_cast<int>(std::round(obj->getPositionY() / 30.0f));
            grid.insert({gx, gy});
        }

        std::string objString;
        auto addObj = [&](int id, float x, float y, int rot, int c1, int c2, int zLayer, int zOrder, float scale = 1.0f) {
            objString += fmt::format(
                "1,{},2,{},3,{},6,{},21,{},22,{},24,{},25,{},32,{};",
                id, x, y, rot, c1, c2, zLayer, zOrder, scale
            );
        };

        for (auto [gx, gy] : grid) {
            float x = gx * 30.0f;
            float y = gy * 30.0f;

            bool openTop    = grid.find({gx, gy + 1}) == grid.end();
            bool openBottom = grid.find({gx, gy - 1}) == grid.end();
            bool openLeft   = grid.find({gx - 1, gy}) == grid.end();
            bool openRight  = grid.find({gx + 1, gy}) == grid.end();

            // Layer 1: Base Structure Fill
            int rot = bp.spinDetails ? (((gx + gy) % 4) * 90) : 0;
            addObj(bp.baseBlockID, x, y, rot, 1, 2, 1, 1);

            // Layer 2: Procedural Interior Details
            if (dist(rng) < bp.detailDensity) {
                int detailRot = bp.spinDetails ? ((gx * 45 + gy * 90) % 360) : 0;
                addObj(bp.innerDetailID, x, y, detailRot, 2, 3, 3, 3, bp.heavyCore ? 0.75f : 0.85f);
            }

            // Extra Core Layering
            if (bp.heavyCore && ((gx + gy) % 2 == 0)) {
                addObj(bp.cornerDecoID, x, y, 0, 3, 2, 3, 5, 0.65f);
            }
// Layer 3: Smart Exposed Edge & Corner Detection
if (bp.addGlow || bp.cleanOutline) {
float offset = bp.cleanOutline ? 14.0f : 15.0f;
if (openTop)    addObj(bp.edgeDecoID, x, y + offset, 0,   2, 2, 5, 10);
if (openBottom) addObj(bp.edgeDecoID, x, y - offset, 180, 3, 3, 5, 10);
if (openLeft)   addObj(bp.edgeDecoID, x - offset, y, -90, 2, 2, 5, 10);
if (openRight)  addObj(bp.edgeDecoID, x + offset, y, 90,  3, 3, 5, 10);
}
// Corner accents where exposed edges meet
if ((openTop && openLeft) || (openTop && openRight)) {
float cx = openLeft ? (x - 10.f) : (x + 10.f);
addObj(bp.cornerDecoID, cx, y + 10.f, 0, 2, 3, 5, 12, 0.55f);
}
// Layer 4: Procedural Air / Background Deco
if (openTop && dist(rng) < bp.airDecoChance) {
float airY = y + 60.f + (std::abs(gx % 3) * 30.f);
addObj(bp.airDecoID, x, airY, 0, 2, 3, -1, 1, 0.9f);
}
}
auto created = m_editorUI->m_editorLayer->createObjectsFromString(objString, true, true);
m_editorUI->selectObjects(created, false);
m_editorUI->updateButtons();
this->onClose(nullptr);
}
public:
static BuiltInAIPopup* create(EditorUI* editorUI) {
auto ret = new BuiltInAIPopup();
if (ret->initAnchored(340.f, 185.f, editorUI)) {
ret->autorelease();
return ret;
}
delete ret;
return nullptr;
}
};
class $modify(AutoDecoEditorUI, EditorUI) {
bool init(LevelEditorLayer* editorLayer) {
if (!EditorUI::init(editorLayer)) return false;
auto spr = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
spr->setScale(0.75f);
auto btn = CCMenuItemSpriteExtra::create(
spr,
this,
menu_selector(AutoDecoEditorUI::onOpenAutoDeco)
);
if (auto menu = this->getChildByID("undo-menu")) {
menu->addChild(btn);
menu->updateLayout();
}
return true;
}
void onOpenAutoDeco(CCObject*) {
auto selected = this->getSelectedObjects();
if (!selected || selected->count() == 0) {
FLAlertLayer::create("Auto Deco", "Select your layout blocks first!", "OK")->show();
return;
}
BuiltInAIPopup::create(this)->show();
}
};
