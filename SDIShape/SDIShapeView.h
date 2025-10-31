
// SDIShapeView.h : interface of the CSDIShapeView class
//

#pragma once


class CSDIShapeView : public CView
{
protected: // create from serialization only
	CSDIShapeView() noexcept;
	DECLARE_DYNCREATE(CSDIShapeView)

// Attributes
public:
	CSDIShapeDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CSDIShapeView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};

#ifndef _DEBUG  // debug version in SDIShapeView.cpp
inline CSDIShapeDoc* CSDIShapeView::GetDocument() const
   { return reinterpret_cast<CSDIShapeDoc*>(m_pDocument); }
#endif

