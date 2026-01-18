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
		wxTextCtrl* TC_MBtileFname;
		wxButton* BN_Go;
		wxStaticText* m_staticText4;
		wxTextCtrl* TC_TileCount;
		wxTextCtrl* TC_Debug;

		// Virtual event handlers, override them in your derived class
		virtual void BN_GoOnButtonClick( wxCommandEvent& event ) { event.Skip(); }


	public:

		MainDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("MBTile Builder"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 500,300 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~MainDialog();

};

