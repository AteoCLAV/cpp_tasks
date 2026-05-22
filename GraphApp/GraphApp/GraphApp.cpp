// GraphApp.cpp : Defines the class behaviors for the application.
//

#include "pch.h"
#include "framework.h"
#include "GraphApp.h"
#include "GraphAppDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CGraphAppApp

BEGIN_MESSAGE_MAP(CGraphAppApp, CWinApp)
    ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()

// CGraphAppApp construction

CGraphAppApp::CGraphAppApp()
{
    // TODO: add construction code here,
    // Place all significant initialization in InitInstance
}

// The one and only CGraphAppApp object

CGraphAppApp theApp;

// CGraphAppApp initialization

BOOL CGraphAppApp::InitInstance()
{
    CWinApp::InitInstance();

    // Initialize OLE libraries
    if (!AfxOleInit())
    {
        AfxMessageBox(L"OLE initialization failed. Make sure that the OLE libraries are the correct version.");
        return FALSE;
    }

    AfxEnableControlContainer();

    // Standard initialization
    // If you are not using these features and wish to reduce the size
    // of your final executable, you should remove from the following
    // the specific initialization routines you do not need
    // Change the registry key under which our settings are stored
    // TODO: You should modify this string to be something appropriate
    // such as the name of your company or organization
    SetRegistryKey(L"GraphApp");

    // Initialize logger
    try {
        std::wstring logPath = GetProfileString(L"Settings", L"LogPath", L"graph_app.log");
        Logger::getInstance().initialize(logPath);
        LOG_INFO(L"Application started");
    }
    catch (const std::exception& e) {
        AfxMessageBox(CString(L"Failed to initialize logger: ") + CString(e.what()));
    }

    CGraphAppDlg dlg;
    m_pMainWnd = &dlg;
    INT_PTR nResponse = dlg.DoModal();
    
    if (nResponse == IDOK)
    {
        // TODO: Place code here to handle when the dialog is
        //  dismissed with OK
    }
    else if (nResponse == IDCANCEL)
    {
        // TODO: Place code here to handle when the dialog is
        //  dismissed with Cancel
    }
    else if (nResponse == -1)
    {
        TRACE(traceAppMsg, 0, "Warning: dialog creation failed, so application is terminating unexpectedly.\n");
        TRACE(traceAppMsg, 0, "Warning: if you are using MFC controls on the dialog, you cannot #define _AFX_NO_MFC_CONTROLS_IN_DIALOGS.\n");
    }

    // Shutdown logger
    Logger::getInstance().close();

    // Delete the shell manager created above
    if (pShellManager != nullptr)
    {
        delete pShellManager;
    }

#if !defined(_AFXDLL) && !defined(_AFX_NO_MFC_CONTROLS_IN_DIALOGS)
    ControlBarCleanUp();
#endif

    // Since the dialog has been closed, return FALSE so that we exit the
    //  application, rather than start the application's message pump.
    return FALSE;
}
