// ConsoleApplication1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <filesystem>

#include "BG_MBTiles.h"


namespace fs = std::filesystem;

int zoomCount[30]{};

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


tile GetSQLEntries(std::string fullPath)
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


MBTileDB MyTiles2;

void InitDB(std::string fname)
{
    MyTiles2.SetMBTilesDataBaseByFileName(fname);
    MyTiles2.bg_CreateMBTileTables();


}

void writeToDB(struct tile t, std::string filePath)
{
    std::vector<char> blob = MyTiles2.readFileAsBlob(filePath);
    MyTiles2.insertTileBlob(t.zoom, t.row, t.col, blob);
}


void ListAllFiles(std::string folder_to_scan)
{
    try {
        for (const auto& entry : fs::recursive_directory_iterator(folder_to_scan)) {
            if (fs::is_regular_file(entry.path()))
            {
                
                tile t = GetSQLEntries(entry.path().string());
                if (-1 == t.zoom) continue;
                if (t.zoom>5) continue;
                std::cout << entry.path().string() << std::endl;
                std::cout << std::format("INT: zoom {}  col {} row {}\r\n", t.zoom, t.col, t.row);

                writeToDB(t, entry.path().string());
                zoomCount[t.zoom]++;
            }
        }
    }
    catch (const fs::filesystem_error& e) 
    {
        std::cerr << "Filesystem error: " << e.what() << std::endl;
    }
}



int main()
{
    InitDB("HugeMaps.mbtiles");

    std::string rootFolder = "C:\\source_im\\ImGUI_DX11_Template_Nov2025\\runFolder\\tiles\\osm"; // Replace with your directory path

    ListAllFiles(rootFolder);
     
    std::cout << std::format("Count by Zoom level");
    for (int i=0;i<30;i++)
        std::cout << std::format("z = {}  Count {}\r\n", i, zoomCount[i]);


    //std::cout << std::format("There are {} tiles", tileList.size());
    
    return 0;







}
