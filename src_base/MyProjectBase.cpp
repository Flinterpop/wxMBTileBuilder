///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "MyProjectBase.h"

///////////////////////////////////////////////////////////////////////////

MainDialog::MainDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer2;
	bSizer2 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer6;
	bSizer6 = new wxBoxSizer( wxVERTICAL );

	wxStaticBoxSizer* sbSizer1;
	sbSizer1 = new wxStaticBoxSizer( new wxStaticBox( this, wxID_ANY, _("Root Folder") ), wxVERTICAL );

	TC_RootFolder = new wxTextCtrl( sbSizer1->GetStaticBox(), wxID_ANY, _("C:\\source_im\\ImGUI_DX11_Template_Nov2025\\runFolder\\tiles\\osm"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizer1->Add( TC_RootFolder, 0, wxALL|wxEXPAND, 5 );

	m_dirPicker1 = new wxDirPickerCtrl( sbSizer1->GetStaticBox(), wxID_ANY, wxT("C:\\source_im\\ImGUI_DX11_Template_Nov2025\\runFolder\\tiles\\osm"), _("Select a folder"), wxDefaultPosition, wxDefaultSize, wxDIRP_DEFAULT_STYLE );
	sbSizer1->Add( m_dirPicker1, 0, wxALL|wxEXPAND, 5 );


	bSizer6->Add( sbSizer1, 0, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizer5;
	sbSizer5 = new wxStaticBoxSizer( new wxStaticBox( this, wxID_ANY, _("MB Tile File Name") ), wxVERTICAL );

	TC_MBtileFname = new wxTextCtrl( sbSizer5->GetStaticBox(), wxID_ANY, _("BigDB.mbtiles"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizer5->Add( TC_MBtileFname, 0, wxALL|wxEXPAND, 5 );

	m_filePicker1 = new wxFilePickerCtrl( sbSizer5->GetStaticBox(), wxID_ANY, wxT("C:\\source_im\\ImGUI_DX11_Template_Nov2025\\runFolder\\mbtiles\\TIleDB.mbtiles"), _("Select a file"), _("*.*"), wxDefaultPosition, wxDefaultSize, wxFLP_SAVE|wxFLP_USE_TEXTCTRL );
	sbSizer5->Add( m_filePicker1, 0, wxALL|wxEXPAND, 5 );


	bSizer6->Add( sbSizer5, 0, wxEXPAND, 5 );

	BN_Go = new wxButton( this, wxID_ANY, _("Build DB (go)"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer6->Add( BN_Go, 0, wxALL, 5 );


	bSizer2->Add( bSizer6, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer5;
	bSizer5 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer3;
	bSizer3 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer7;
	bSizer7 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText4 = new wxStaticText( this, wxID_ANY, _("Tile Count"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText4->Wrap( -1 );
	bSizer7->Add( m_staticText4, 0, wxALL, 5 );

	TC_TileCount = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer7->Add( TC_TileCount, 0, wxALL, 5 );


	bSizer3->Add( bSizer7, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer8;
	bSizer8 = new wxBoxSizer( wxVERTICAL );

	TC_Debug = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE );
	bSizer8->Add( TC_Debug, 1, wxALL|wxEXPAND, 5 );


	bSizer3->Add( bSizer8, 1, wxEXPAND, 5 );


	bSizer5->Add( bSizer3, 1, wxEXPAND, 5 );


	bSizer2->Add( bSizer5, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer2 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_dirPicker1->Connect( wxEVT_COMMAND_DIRPICKER_CHANGED, wxFileDirPickerEventHandler( MainDialog::m_dirPicker1OnDirChanged ), NULL, this );
	m_filePicker1->Connect( wxEVT_COMMAND_FILEPICKER_CHANGED, wxFileDirPickerEventHandler( MainDialog::m_filePicker1OnFileChanged ), NULL, this );
	BN_Go->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MainDialog::BN_GoOnButtonClick ), NULL, this );
}

MainDialog::~MainDialog()
{
}
