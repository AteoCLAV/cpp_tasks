// GraphAppDlg.h : header file
//

#pragma once
#include "GraphApp.h"

// CGraphAppDlg dialog
class CGraphAppDlg : public CDialog
{
    // Construction
public:
    CGraphAppDlg(CWnd* pParent = nullptr);  // standard constructor

    // Dialog Data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_GRAPHAPP_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Implementation
protected:
    DECLARE_MESSAGE_MAP()

public:
    afx_msg void OnBnClickedLoad();
    afx_msg void OnBnClickedCompute();
    afx_msg void OnBnClickedSave();
    afx_msg void OnBnClickedExit();

private:
    void DisplayGraphInfo();
    void DisplayLayers(const Graph::LayerMap& layers);
    void AddLogMessage(const std::wstring& message);

    Graph m_graph;
    Graph::LayerMap m_currentLayers;
    
    CEdit m_editGraphInfo;
    CEdit m_editLayers;
    CEdit m_editStartVertex;
    CEdit m_editLog;
    CButton m_btnLoad;
    CButton m_btnCompute;
    CButton m_btnSave;
    
    std::wstring m_currentFilePath;
};
