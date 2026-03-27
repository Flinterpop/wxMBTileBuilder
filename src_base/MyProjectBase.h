///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
#include <wx/intl.h>
#include <wx/string.h>
#include <wx/textctrl.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/filepicker.h>
#include <wx/sizer.h>
#include <wx/statbox.h>
#include <wx/button.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/stattext.h>
#include <wx/frame.h>

///////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
/// Class MainDialog
///////////////////////////////////////////////////////////////////////////////
class MainDialog : public wxFrame
{
	private:

	protected:
		wxTextCtrl* TC_RootFolder;
		wxDirPickerCtrl* m_dirPicker1;
		wxTextCtrl* TC_MBtileFname;
		wxFilePickerCtrl* m_filePicker1;
		wxButton* BN_Go;
		wxStaticText* m_staticText4;
		wxTextCtrl* TC_TileCount;
		wxTextCtrl* TC_Debug;

		// Virtual event handlers, override them in your derived class
		virtual void m_dirPicker1OnDirChanged( wxFileDirPickerEvent& event ) { event.Skip(); }
		virtual void m_filePicker1OnFileChanged( wxFileDirPickerEvent& event ) { event.Skip(); }
		virtual void BN_GoOnButtonClick( wxCommandEvent& event ) { event.Skip(); }


	public:

		MainDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("MBTile Builder"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 759,571 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~MainDialog();

};

