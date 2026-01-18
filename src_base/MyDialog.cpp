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



void MyDialog::BN_GoOnButtonClick(wxCommandEvent& event)
{
    std::string fname = TC_MBtileFname->GetValue().ToStdString();
    std::string rootFolder = TC_RootFolder->GetValue().ToStdString();

    InitDB(fname);

    //std::string rootFolder = "C:\\source_im\\ImGUI_DX11_Template_Nov2025\\runFolder\\tiles\\osm"; // Replace with your directory path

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



