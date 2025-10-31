
// SDIShapeView.cpp : implementation of the CSDIShapeView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "SDIShape.h"
#endif

#include "SDIShapeDoc.h"
#include "SDIShapeView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CSDIShapeView

IMPLEMENT_DYNCREATE(CSDIShapeView, CView)

BEGIN_MESSAGE_MAP(CSDIShapeView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

// CSDIShapeView construction/destruction

CSDIShapeView::CSDIShapeView() noexcept
{
	// TODO: add construction code here

}

CSDIShapeView::~CSDIShapeView()
{
}

BOOL CSDIShapeView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CSDIShapeView drawing

void CSDIShapeView::OnDraw(CDC* pDC)
{
	CSDIShapeDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	int r = 50;
	int nCount = pDoc->GetShapeCount();
	for (int i = 0; i < nCount; i++)
	{
		CPoint ptCenter = pDoc->GetCenter(i);
		COLORREF clr = pDoc->GetColor(i);
		CPen pen;
		CBrush brush;

		pen.CreatePen(PS_SOLID, 1, clr);
		brush.CreateSolidBrush(clr);

		pDC->SelectObject(&pen);
		pDC->SelectObject(&brush);

		pDC->Ellipse(ptCenter.x - r, ptCenter.y-r,ptCenter.x+r,ptCenter.y+r);
	}
}


// CSDIShapeView printing

BOOL CSDIShapeView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CSDIShapeView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CSDIShapeView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CSDIShapeView diagnostics

#ifdef _DEBUG
void CSDIShapeView::AssertValid() const
{
	CView::AssertValid();
}

void CSDIShapeView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CSDIShapeDoc* CSDIShapeView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSDIShapeDoc)));
	return (CSDIShapeDoc*)m_pDocument;
}
#endif //_DEBUG


// CSDIShapeView message handlers

void CSDIShapeView::OnLButtonDown(UINT nFlags, CPoint point)
{
	CSDIShapeDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	COLORREF clr = RGB(rand(),rand(),rand());
	pDoc->AddShape(point, clr);

	Invalidate();
	

	CView::OnLButtonDown(nFlags, point);
}
