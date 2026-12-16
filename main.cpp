#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AllBlocksUI, EditorUI) {
	struct Fields {
		CCArray* allBar = nullptr;
	};

	$override
	bool init(LevelEditorLayer* lel) {
		if (!EditorUI::init(lel)) return false;

		auto winSize = CCDirector::get()->getWinSize();

		// 1~4000번 오브젝트 전부 버튼으로 생성 (없는 ID는 건너뜀)
		auto btns = CCArray::create();
		for (int id = 1; id <= 4000; ++id) {
			if (auto b = this->getCreateBtn(id, 4)) {
				btns->addObject(b);
			}
		}

		auto bar = EditButtonBar::create(
			btns, {winSize.width / 2 - 5.f, 90.f}, 0, false, 12, 2
		);
		bar->setVisible(false);
		bar->setTag(9001);
		this->addChild(bar, 10);

		// "ALL" 토글 버튼
		auto label = CCLabelBMFont::create("ALL", "bigFont.fnt");
		label->setScale(0.5f);
		auto btn = CCMenuItemSpriteExtra::create(
			label, this, menu_selector(AllBlocksUI::onToggleAll)
		);
		auto menu = CCMenu::create();
		menu->addChild(btn);
		menu->setPosition({winSize.width - 40.f, winSize.height - 30.f});
		this->addChild(menu, 11);

		return true;
	}

	void onToggleAll(CCObject*) {
		auto bar = this->getChildByTag(9001);
		if (!bar) return;
		bool show = !bar->isVisible();

		// 기존 빌드 탭 숨김/복원
		for (auto b : CCArrayExt<CCNode*>(m_createButtonBars)) {
			b->setVisible(!show && b == m_createButtonBars->objectAtIndex(m_selectedTab));
		}
		bar->setVisible(show);
	}
};
