#pragma once

#include <cstdint> 
#include <fstream>
#include <string>
#include <vector>

#include "DataTypes.h"
#include "Map.h"

class WADLoader
{
public:
    WADLoader(std::string sWADFilePath);
   
    ~WADLoader();

    bool LoadWAD();
    int32_t LoadMapData(Map& NewMap) const;
    void Close();

protected:
    bool OpenAndLoad();
    bool ReadDirectories();

    int32_t GetMapDataIndexOffset(Map& NewMap) const;

    int32_t ReadMapVertex(Map& NewMap, int32_t vertex_offset) const;
    int32_t ReadMapLinedef(Map& NewMap, int32_t linedef_offset) const;
    int32_t ReadMapThing(Map& NewMap, int32_t thing_offset) const;
    int32_t ReadNode(Map& NewMap, int32_t node_offset) const;

private:

    std::string m_sWADFilePath;
    std::ifstream m_WADFile;

    uint8_t *m_WADData;

    std::vector<Directory> m_WADDirectories;
};
