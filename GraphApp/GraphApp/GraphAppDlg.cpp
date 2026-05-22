// GraphAppDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "GraphApp.h"
#include "GraphAppDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
    CAboutDlg();

    // Dialog Data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_ABOUTBOX };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Implementation
protected:
    DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CGraphAppDlg dialog


CGraphAppDlg::CGraphAppDlg(CWnd* pParent /*=nullptr*/)
    : CDialog(IDD_GRAPHAPP_DIALOG, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CGraphAppDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_EDIT_GRAPH_INFO, m_editGraphInfo);
    DDX_Control(pDX, IDC_EDIT_LAYERS, m_editLayers);
    DDX_Control(pDX, IDC_EDIT_START_VERTEX, m_editStartVertex);
    DDX_Control(pDX, IDC_EDIT_LOG, m_editLog);
    DDX_Control(pDX, IDC_BTN_LOAD, m_btnLoad);
    DDX_Control(pDX, IDC_BTN_COMPUTE, m_btnCompute);
    DDX_Control(pDX, IDC_BTN_SAVE, m_btnSave);
}

BEGIN_MESSAGE_MAP(CGraphAppDlg, CDialog)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_BTN_LOAD, &CGraphAppDlg::OnBnClickedLoad)
    ON_BN_CLICKED(IDC_BTN_COMPUTE, &CGraphAppDlg::OnBnClickedCompute)
    ON_BN_CLICKED(IDC_BTN_SAVE, &CGraphAppDlg::OnBnClickedSave)
    ON_BN_CLICKED(IDC_BTN_EXIT, &CGraphAppDlg::OnBnClickedExit)
END_MESSAGE_MAP()


// CGraphAppDlg message handlers

BOOL CGraphAppDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    // Add "About..." menu item to system menu.

    // IDM_ABOUTBOX must be in the system command range.
    ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
    ASSERT(IDM_ABOUTBOX < 0xF000);

    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != nullptr)
    {
        BOOL bNameValid;
        CString strAboutMenu;
        bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
        ASSERT(bNameValid);
        if (!strAboutMenu.IsEmpty())
        {
            pSysMenu->AppendMenu(MF_SEPARATOR);
            pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
        }
    }

    // Set the icon for this dialog.  The framework does this automatically
    //  when the application's main window is not a dialog
    SetIcon(m_hIcon, TRUE);         // Set big icon
    SetIcon(m_hIcon, FALSE);        // Set small icon

    // TODO: Add extra initialization here
    LOG_INFO(L"Dialog initialized");
    AddLogMessage(L"Application ready. Load a graph file to begin.");

    return TRUE;  // return TRUE  unless you set the focus to a control
}

void CGraphAppDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX)
    {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    }
    else
    {
        CDialog::OnSysCommand(nID, lParam);
    }
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CGraphAppDlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this); // device context for painting

        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

        // Center icon in client rectangle
        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        // Draw the icon
        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialog::OnPaint();
    }
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CGraphAppDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

void CGraphAppDlg::OnBnClickedLoad()
{
    LOG_INFO(L"Load button clicked");
    
    try {
        CFileDialog fileDialog(TRUE, L"txt", nullptr,
            OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
            L"Text Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);

        if (fileDialog.DoModal() == IDOK)
        {
            m_currentFilePath = fileDialog.GetPathName();
            
            m_graph.loadFromFile(m_currentFilePath);
            
            DisplayGraphInfo();
            AddLogMessage(L"Graph loaded successfully from: " + m_currentFilePath);
            
            // Enable compute button
            m_btnCompute.EnableWindow(TRUE);
        }
    }
    catch (const std::exception& e) {
        LOG_ERROR(L"Error loading graph: " + std::wstring(e.what()));
        AfxMessageBox(CString(L"Error loading graph: ") + CString(e.what()));
        AddLogMessage(L"Error: Failed to load graph");
    }
    catch (...) {
        LOG_ERROR(L"Unknown error loading graph");
        AfxMessageBox(L"Unknown error occurred while loading graph");
        AddLogMessage(L"Error: Unknown error loading graph");
    }
}

void CGraphAppDlg::OnBnClickedCompute()
{
    LOG_INFO(L"Compute button clicked");
    
    try {
        // Get start vertex from edit control
        CString strStartVertex;
        m_editStartVertex.GetWindowText(strStartVertex);
        
        if (strStartVertex.IsEmpty()) {
            throw std::invalid_argument("Please enter a start vertex number");
        }

        int startVertex = _ttoi(strStartVertex);
        
        if (!m_graph.hasVertex(startVertex)) {
            throw std::out_of_range("Vertex " + std::to_string(startVertex) + " not found in graph");
        }

        // Compute layers
        m_currentLayers = m_graph.computeLayers(startVertex);
        
        // Display results
        DisplayLayers(m_currentLayers);
        AddLogMessage(L"Layers computed successfully starting from vertex " + 
                     std::to_wstring(startVertex));
        
        // Enable save button
        m_btnSave.EnableWindow(TRUE);
    }
    catch (const std::exception& e) {
        LOG_ERROR(L"Error computing layers: " + std::wstring(e.what()));
        AfxMessageBox(CString(L"Error computing layers: ") + CString(e.what()));
        AddLogMessage(L"Error: Failed to compute layers");
    }
    catch (...) {
        LOG_ERROR(L"Unknown error computing layers");
        AfxMessageBox(L"Unknown error occurred while computing layers");
        AddLogMessage(L"Error: Unknown error computing layers");
    }
}

void CGraphAppDlg::OnBnClickedSave()
{
    LOG_INFO(L"Save button clicked");
    
    try {
        CFileDialog fileDialog(FALSE, L"txt", L"layers_output.txt",
            OFN_OVERWRITEPROMPT,
            L"Text Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);

        if (fileDialog.DoModal() == IDOK)
        {
            std::wstring outputPath = fileDialog.GetPathName();
            
            m_graph.saveLayersToFile(outputPath, m_currentLayers);
            
            AddLogMessage(L"Layers saved to: " + outputPath);
            AfxMessageBox(L"Layers saved successfully!");
        }
    }
    catch (const std::exception& e) {
        LOG_ERROR(L"Error saving layers: " + std::wstring(e.what()));
        AfxMessageBox(CString(L"Error saving layers: ") + CString(e.what()));
        AddLogMessage(L"Error: Failed to save layers");
    }
    catch (...) {
        LOG_ERROR(L"Unknown error saving layers");
        AfxMessageBox(L"Unknown error occurred while saving layers");
        AddLogMessage(L"Error: Unknown error saving layers");
    }
}

void CGraphAppDlg::OnBnClickedExit()
{
    LOG_INFO(L"Exit button clicked");
    OnCancel();
}

void CGraphAppDlg::DisplayGraphInfo()
{
    try {
        auto vertices = m_graph.getAllVertices();
        
        CString strInfo;
        strInfo.Format(L"Graph Information:\r\n");
        strInfo += L"==================\r\n";
        strInfo += L"Total vertices: " + std::to_wstring(vertices.size()).c_str();
        strInfo += L"\r\n\r\nVertices: ";
        
        for (size_t i = 0; i < vertices.size(); ++i) {
            strInfo += std::to_wstring(vertices[i]).c_str();
            if (i < vertices.size() - 1) {
                strInfo += L", ";
            }
        }
        
        m_editGraphInfo.SetWindowText(strInfo);
    }
    catch (const std::exception& e) {
        LOG_ERROR(L"Error displaying graph info: " + std::wstring(e.what()));
    }
}

void CGraphAppDlg::DisplayLayers(const Graph::LayerMap& layers)
{
    try {
        // Group vertices by layer
        std::map<int, std::vector<Graph::Vertex>> layerGroups;
        for (const auto& pair : layers) {
            layerGroups[pair.second].push_back(pair.first);
        }

        // Sort vertices within each layer
        for (auto& pair : layerGroups) {
            std::sort(pair.second.begin(), pair.second.end());
        }

        CString strLayers;
        strLayers = L"Vertices by Layers:\r\n";
        strLayers += L"===================\r\n\r\n";

        for (const auto& pair : layerGroups) {
            strLayers += L"Layer " + std::to_wstring(pair.first).c_str() + L": ";
            for (size_t i = 0; i < pair.second.size(); ++i) {
                strLayers += std::to_wstring(pair.second[i]).c_str();
                if (i < pair.second.size() - 1) {
                    strLayers += L", ";
                }
            }
            strLayers += L"\r\n";
        }

        m_editLayers.SetWindowText(strLayers);
    }
    catch (const std::exception& e) {
        LOG_ERROR(L"Error displaying layers: " + std::wstring(e.what()));
    }
}

void CGraphAppDlg::AddLogMessage(const std::wstring& message)
{
    CString strCurrentLog;
    m_editLog.GetWindowText(strCurrentLog);
    
    // Get current time
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    
    CString strTime;
    strTime.Format(L"%04d-%02d-%02d %02d:%02d:%02d",
        tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
        tm.tm_hour, tm.tm_min, tm.tm_sec);
    
    CString strNewLog;
    strNewLog.Format(L"[%s] %s\r\n%s", strTime, message.c_str(), strCurrentLog);
    
    m_editLog.SetWindowText(strNewLog);
}
