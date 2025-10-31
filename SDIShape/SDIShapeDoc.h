
// SDIShapeDoc.h : interface of the CSDIShapeDoc class
//


#pragma once


class CSDIShapeDoc : public CDocument
{
protected: // create from serialization only
	CSDIShapeDoc() noexcept;
	DECLARE_DYNCREATE(CSDIShapeDoc)

// Attributes
public:
	CArray<CPoint, CPoint> m_centerArray;
	CArray<COLORREF, COLORREF> m_colorArray;
// Operations
public:
	int GetShapeCount();
	CPoint GetCenter(int nIndex);
	COLORREF GetColor(int nIndex);
	void AddShape(CPoint ptCenter, COLORREF clr);


// Overrides
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// Implementation
public:
	virtual ~CSDIShapeDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// Helper function that sets search content for a Search Handler
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
};
