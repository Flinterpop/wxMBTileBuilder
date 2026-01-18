#include <wx/wxprec.h>
#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

//#include <wx/fs_mem.h> // Required for wxMemoryFSHandler
#include <wx/config.h> // Required for the persistence manager to use a config file
#include <wx/persist.h> // Required for persistence features
//#include <wx/persist/toplevel.h> // Required for persistent top-level windows

#include <wx/wx.h>
#include <wx/fileconf.h>
#include <wx/filename.h>
#include <wx/stdpaths.h>

#include "MyDialog.h"

MyDialog* pMyDialog;

class MyApp : public wxApp
{
public:
    virtual bool OnInit();
};


wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit()
{
    // Initialize the configuration manager (e.g., writes to a file or registry)
   // The persistence manager uses this implicitly.
    wxConfig::Set(new wxFileConfig("wxMBTileBuilder_Settings", "BungeeStudios"));

    //wxConfigBase::Set(configFile);

    //wxInitAllImageHandlers(); // Loads handlers for GIF, PNG, BMP, JPEG, TIFF, etc.
    // Register the memory file system handler
    //wxFileSystem::AddHandler(new wxMemoryFSHandler);

    pMyDialog = new MyDialog(nullptr);
    pMyDialog->Show(true);



    return true;
}

