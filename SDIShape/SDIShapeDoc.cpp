
// SDIShapeDoc.cpp : implementation of the CSDIShapeDoc class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "SDIShape.h"
#endif

#include "SDIShapeDoc.h"

#include <propkey.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CSDIShapeDoc

IMPLEMENT_DYNCREATE(CSDIShapeDoc, CDocument)

BEGIN_MESSAGE_MAP(CSDIShapeDoc, CDocument)
END_MESSAGE_MAP()


// CSDIShapeDoc construction/destruction

CSDIShapeDoc::CSDIShapeDoc() noexcept
{
	// TODO: add one-time construction code here

}

CSDIShapeDoc::~CSDIShapeDoc()
{
}

int CSDIShapeDoc::GetShapeCount()
{
	return m_centerArray.GetCount();
}

CPoint CSDIShapeDoc::GetCenter(int nIndex)
{
	return CPoint(m_centerArray[nIndex]);
}

COLORREF CSDIShapeDoc::GetColor(int nIndex)
{
	return COLORREF(m_colorArray[nIndex]);
}

void CSDIShapeDoc::AddShape(CPoint ptCenter, COLORREF clr)
{
	m_centerArray.Add(ptCenter);
	m_colorArray.Add(clr);
}

BOOL CSDIShapeDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}




// CSDIShapeDoc serialization

void CSDIShapeDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		int nCount = GetShapeCount();
		ar << nCount;

		for (int i = 0; i < nCount; i++)
		{
			CPoint ptCenter = GetCenter(i);
			COLORREF clr = GetColor(i);
			ar << ptCenter;
			ar << clr;
		}
	}
	else
	{
		int nCount = 0;
		CPoint ptCenter;
		COLORREF clr;
		ar >> nCount;
		for (int i = 0; i < nCount; i++)
		{
			ar >> ptCenter;
			ar >> clr;
			AddShape(ptCenter, clr);
		}
	}
}

#ifdef SHARED_HANDLERS

	// Support for thumbnails
	void CSDIShapeDoc::OnDrawThumbnail(CDC & dc, LPRECT lprcBounds)
	{
		// Modify this code to draw the document's data
		dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

		CString strText = _T("TODO: implement thumbnail drawing here");
		LOGFONT lf;

		CFont* pDefaultGUIFont = CFont::FromHandle((HFONT)GetStockObject(DEFAULT_GUI_FONT));
		pDefaultGUIFont->GetLogFont(&lf);
		lf.lfHeight = 36;

		CFont fontDraw;
		fontDraw.CreateFontIndirect(&lf);

		CFont* pOldFont = dc.SelectObject(&fontDraw);
		dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
		dc.SelectObject(pOldFont);
	}

	// Support for Search Handlers
	void CSDIShapeDoc::InitializeSearchContent()
	{
		CString strSearchContent;
		// Set search contents from document's data.
		// The content parts should be separated by ";"

		// For example:  strSearchContent = _T("point;rectangle;circle;ole object;");
		SetSearchContent(strSearchContent);
	}

	void CSDIShapeDoc::SetSearchContent(const CString & value)
	{
		if (value.IsEmpty())
		{
			RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
		}
		else
		{
			CMFCFilterChunkValueImpl* pChunk = nullptr;
			ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
			if (pChunk != nullptr)
			{
				pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
				SetChunkValue(pChunk);
			}
		}
	}

#endif // SHARED_HANDLERS

	// CSDIShapeDoc diagnostics

#ifdef _DEBUG
	void CSDIShapeDoc::AssertValid() const
	{
		CDocument::AssertValid();
	}

	void CSDIShapeDoc::Dump(CDumpContext & dc) const
	{
		CDocument::Dump(dc);
	}
#endif //_DEBUG



// CSDIShapeDoc commands
