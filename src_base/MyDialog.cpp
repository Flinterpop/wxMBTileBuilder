#include "MyDialog.h"




#include <filesystem>

//#include "BG_MBTiles.h"


namespace fs = std::filesystem;



tile MyDialog::GetSQLEntries(std::string fullPath)
{
    fs::path p{ fullPath };

    auto JustThePath = p.parent_path();
    std::string r = p.stem().string();

    std::string z{};
    std::string c{};
    for (const auto& component : JustThePath)
    {
        z = c;
        c = component.string();
    }
    //std::cout << std::format("STR: zoom {}  col {} row {}\r\n", z, c, r);

    try
    {
        int row = stoi(r);
        int zoom = stoi(z);
        int col = stoi(c);
        tile t(zoom, col, row);
        //std::cout << std::format("INT: zoom {}  col {} row {}\r\n", zoom, col, row);
        return t;
    }
    catch (...)
    {

    }
    return tile(-1, -1, -1);
}


size_t count_files_recursively(const fs::path& path) {
    size_t count = 0;
    try {
        for (const auto& entry : fs::recursive_directory_iterator(path)) {
            if (fs::is_regular_file(entry)) {
                count++;
            }
        }
    }
    catch (fs::filesystem_error const& ex) {
        std::cerr << "Error during recursive iteration: " << ex.what() << std::endl;
    }
    return count;
}



void MyDialog::InitDB(std::string fname)
{
    MyTiles2.SetMBTilesDataBaseByFileName(fname);
    MyTiles2.bg_CreateMBTileTables();


}

void MyDialog::writeToDB(struct tile t, std::string filePath)
{
    std::vector<char> blob = MyTiles2.readFileAsBlob(filePath);
    MyTiles2.insertTileBlob(t.zoom, t.row, t.col, blob);
}


void MyDialog::ListAllFiles(std::string folder_to_scan)
{
    /*
    fs::path dir_path = folder_to_scan;
    size_t total_files = count_files_recursively(dir_path);
    pme(std::format("Total regular files (recursively):  {}\r\n", total_files));
    */


    MyTiles2.initWrite();


    try {
        int tileCount{};
        for (const auto& entry : fs::recursive_directory_iterator(folder_to_scan)) {
            if (fs::is_regular_file(entry.path()))
            {

                tile t = GetSQLEntries(entry.path().string());
                if (-1 == t.zoom) continue;
                //if (t.zoom > 5) continue;
                //wxLogMessage("%s", entry.path().string());
                //wxLogMessage("INT: zoom %d  col %d row %d", t.zoom, t.col, t.row);

                //writeToDB(t, entry.path().string());

                std::string filePath = entry.path().string();
                std::vector<char> blob = MyTiles2.readFileAsBlob(filePath);
                MyTiles2.insertTileBlob(t.zoom, t.row, t.col, blob);

                zoomCount[t.zoom]++;
                tileCount++;
                TC_TileCount->SetValue(std::to_string(tileCount));
                if (0 == tileCount % 100)
                {
                    pme(std::format("Tile Written to DB: {}\r\n", tileCount));
                }


            }
        }
    }
    catch (const fs::filesystem_error& e)
    {
        wxLogMessage("Filesystem error: %s", e.what());
    }

    MyTiles2._sqlite3_finalize();



}


/*
void MyDialog::ListAllFiles(std::string folder_to_scan)
{
    fs::path dir_path = folder_to_scan;
    size_t total_files = count_files_recursively(dir_path);
    pme(std::format("Total regular files (recursively):  {}\r\n", total_files));


    try {
        int tileCount{};
        for (const auto& entry : fs::recursive_directory_iterator(folder_to_scan)) {
            if (fs::is_regular_file(entry.path()))
            {

                tile t = GetSQLEntries(entry.path().string());
                if (-1 == t.zoom) continue;
                if (t.zoom > 5) continue;
                std::cout << entry.path().string() << std::endl;
                std::cout << std::format("INT: zoom {}  col {} row {}\r\n", t.zoom, t.col, t.row);

                writeToDB(t, entry.path().string());
                zoomCount[t.zoom]++;
                tileCount++;
                TC_TileCount->SetValue(std::to_string(tileCount));
                if (0 == tileCount % 50)
                {
                    pme(std::format("Tile Written to DB: {}\r\n",tileCount));
                }
                

            }
        }
    }
    catch (const fs::filesystem_error& e)
    {
        std::cerr << "Filesystem error: " << e.what() << std::endl;
    }
}
*/

void MyDialog::m_dirPicker1OnDirChanged(wxFileDirPickerEvent& event)
{
    TC_RootFolder->SetValue(m_dirPicker1->GetTextCtrlValue());
}


void MyDialog::m_filePicker1OnFileChanged(wxFileDirPickerEvent& event)
{
    TC_MBtileFname->SetValue(m_filePicker1->GetTextCtrlValue());
}


void MyDialog::BN_GoOnButtonClick(wxCommandEvent& event)
{
    std::string fname = TC_MBtileFname->GetValue().ToStdString();
    
    InitDB(fname);

    std::string rootFolder = TC_RootFolder->GetValue().ToStdString();
    rootFolder = m_dirPicker1->GetTextCtrlValue();
    TC_RootFolder->SetValue(rootFolder);
    //std::string rootFolder = "C:\\source_im\\ImGUI_DX11_Template_Nov2025\\runFolder\\tiles\\osm"; // Replace with your directory path
    pme(std::format("Root Folder: {}", rootFolder.c_str()) );

    ListAllFiles(rootFolder);

    pme("Count by Zoom level");

    int totalTiles{};
    for (int i = 0; i < 25; i++)
    {
        pme(std::format("z = {}  Count {}\r\n", i, zoomCount[i]));
        totalTiles += zoomCount[i];
    }
    pme(std::format("Total Number of tiles: {}", totalTiles));


        




}



