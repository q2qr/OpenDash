#include "CCIndexPath.h"
USING_NS_CC;

// no out-of-line copy in the 1.71 x86 binary: always inlined as
// new CCIndexPath, row/section stores, autorelease (see CCTableView::checkBoundaryOfContent)
CCIndexPath* CCIndexPath::CCIndexPathWithSectionRow(int section, int row)
{
	CCIndexPath* indexPath = new CCIndexPath();
	indexPath->m_section = section;
	indexPath->m_row = row;
	indexPath->autorelease();
	return indexPath;
}

// inlined in the binary: copies every CCObject field after the vtable, then row/section
// (see the cell->m_indexPath stores in CCTableView::reloadData)
CCIndexPath& CCIndexPath::operator=(const CCIndexPath& other)
{
	CCObject::operator=(other);
	m_row = other.m_row;
	m_section = other.m_section;
	return *this;
}
