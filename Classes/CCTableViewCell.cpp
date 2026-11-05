#include "CCTableViewCell.h"
#include "CCTableView.h"
USING_NS_CC;

CCTableViewCell::CCTableViewCell(const char* identifier, float width, float height)
{
	m_tableView = NULL;
	m_width = width;
	m_height = height;

	m_backgroundLayer = CCLayerColor::create(ccc4(0, 0, 0, 0), width, height);
	addChild(m_backgroundLayer, -1);

	m_mainLayer = CCLayer::create();
	addChild(m_mainLayer);

	m_cellIdentifier = std::string(identifier);
	m_editable = false;
	m_delBtnColor = ccc3(255, 0, 0);

	m_deleteButton = CCMenuItemLabel::create(CCLabelTTF::create("Delete", "Arial", 16.0f), this, menu_selector(CCTableViewCell::deleteButtonSelector));
	m_deleteMenu = CCMenu::create(m_deleteButton, NULL);
	addChild(m_deleteMenu, 20);

	showDeleteButton(false);
}

CCTableViewCell::~CCTableViewCell()
{
	removeAllChildrenWithCleanup(true);
}

void CCTableViewCell::deleteButtonSelector(CCObject* sender)
{
	if (m_tableView)
		m_tableView->deleteCCTableViewCell(this);
}

bool CCTableViewCell::isDeleteButtonShow()
{
	return m_deleteMenu->isVisible();
}

void CCTableViewCell::resetDeleteButtonPosition()
{
	if (!m_deleteButton)
		return;

	float y = getContentSize().height * 0.5f;
	CCPoint pos(getContentSize().width - m_deleteButton->getContentSize().width * 0.5 - 8.0, y);
	m_deleteButton->getParent()->setPosition(pos);
	m_deleteButton->setColor(m_delBtnColor);
}

// the binary ignores the argument and always hides both
void CCTableViewCell::showDeleteButton(bool show)
{
	m_deleteMenu->setVisible(false);
	m_deleteButton->setVisible(false);
}

void CCTableViewCell::updateVisibility()
{
	if (!m_tableView)
		return;

	float height = getContentSize().height;
	float tableHeight = m_tableView->getContentSize().height;
	float y = getParent()->getPosition().y + getPosition().y;

	if (y > tableHeight || -height > y)
		setVisible(false);
	else
		setVisible(true);
}
