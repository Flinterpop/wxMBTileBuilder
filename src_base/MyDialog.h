#ifndef __MyProject2MBTileBuilderDialog__
#define __MyProject2MBTileBuilderDialog__

#include <wx/log.h>

#include "MyProjectBase.h"
#include "BG_MBTiles.h"



struct tile
{
	tile(int z, int c, int r)
	{
		zoom = z;
		row = r;
		col = c;
	}
	int zoom{};
	int col{};
	int row{};
};





class MyDialog : public MainDialog
{
	protected:
		void BN_GoOnButtonClick( wxCommandEvent& event );
		void m_dirPicker1OnDirChanged(wxFileDirPickerEvent& event) override;
		void m_filePicker1OnFileChanged(wxFileDirPickerEvent& event) override;

		int zoomCount[30]{};

		MBTileDB MyTiles2;


		tile GetSQLEntries(std::string fullPath);
		void InitDB(std::string fname);
		void writeToDB(struct tile t, std::string filePath);
		void ListAllFiles(std::string folder_to_scan);




	public:
		MyDialog( wxWindow* parent );


		wxLogWindow* logWin{};

		void  pme(std::string  buf)
		{
			if (TC_Debug->GetNumberOfLines() > 1000) TC_Debug->Clear();
			TC_Debug->AppendText(buf);
		}

};

#endif 
