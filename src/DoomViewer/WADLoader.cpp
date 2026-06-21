#include "WADLoader.h"

#include <iostream>

#include "WADReader.h"

using namespace std;

WADLoader::WADLoader(string sWADFilePath) : m_WADData(NULL), m_sWADFilePath(sWADFilePath)
{
}

WADLoader::~WADLoader()
{
    delete[] m_WADData;
    m_WADData = NULL;
}

bool WADLoader::LoadWAD()
{
    if (!OpenAndLoad())
    {
        return false;
    }

    if (!ReadDirectories())
    {
        return false;
    }

    return true;
}

bool WADLoader::OpenAndLoad()
{
    cout << "Info: Loading WAD file: " << m_sWADFilePath << endl;

    m_WADFile.open(m_sWADFilePath, ifstream::binary);
    if (!m_WADFile.is_open())
    {
        cout << "Error: Failed to open WAD file" << m_sWADFilePath << endl;
        return false;
    }

    m_WADFile.seekg(0, m_WADFile.end);
    size_t length = m_WADFile.tellg();

    if (m_WADData)
    {
        delete[] m_WADData;
        m_WADData = NULL;
    }

    m_WADData = new uint8_t[length];
    if (m_WADData == NULL)
    {
        cout << "Error: Failed allocate memory for WAD file of size " << length << endl;
        return false;
    }

    m_WADFile.seekg(0, ifstream::beg);
    m_WADFile.read((char *)m_WADData, length);

    m_WADFile.close();

    cout << "Info: Loading complete." << endl;
    return true;
}

bool WADLoader::ReadDirectories()
{
    WADReader reader;

    Header header;
    reader.ReadHeaderData(m_WADData, 0, header);

    std::cout << header.WADType << std::endl;
    std::cout << header.DirectoryCount << std::endl;
    std::cout << header.DirectoryOffset << std::endl;
    std::cout << std::endl << std::endl;

    Directory directory;

    for (unsigned int i = 0; i < header.DirectoryCount; ++i)
    {
        reader.ReadDirectoryData(m_WADData, header.DirectoryOffset + i * DIRECTORY_SIZE, directory);

        m_WADDirectories.push_back(directory);
    }

    return true;
}



int32_t WADLoader::GetMapDataIndexOffset(Map& NewMap) const
{
    int32_t ret = -1;
    for (int32_t index = 0; index < m_WADDirectories.size(); ++index)
    {
        if (strcmp(m_WADDirectories[index].LumpName, NewMap.GetName().c_str()) == 0)
        {
            return index;
        }
    }

    return ret;
}


int32_t WADLoader::LoadMapData(Map& NewMap) const
{
    NewMap.Reset();
    
    int32_t index = GetMapDataIndexOffset(NewMap);
    if (index < 0)
    {
        return -1;
    }

    int32_t vertext_dic_begin = index + EWADLUMPINDEX::VERTEXES;
    if (!ReadMapVertex(NewMap, vertext_dic_begin))
    {
        return -1;
    }

    int32_t linedef_begin = index + EWADLUMPINDEX::LINEDEFS;
    if (!ReadMapLinedef(NewMap, linedef_begin))
    {
        return -1;
    }

    int32_t thing_begin = index + EWADLUMPINDEX::THINGS;
    if (!ReadMapThing(NewMap, thing_begin))
    {
        return -1;
    }

    int32_t node_begin = index + EWADLUMPINDEX::NODES;
    if (!ReadNode(NewMap, node_begin))
    {
        return -1;
    }

    return 0;
}


void WADLoader::Close()
{
    m_WADFile.close();

    if (m_WADData)
    {
        delete[] m_WADData;
        m_WADData = nullptr;
    }
}


int32_t WADLoader::ReadMapVertex(Map& NewMap, int32_t vertex_offset) const
{
    // 简单校验下
    if (strcmp(m_WADDirectories[vertex_offset].LumpName, WADLUMPINDEXNAME::VERTEXES) != 0)
    {
        return 0;
    }

    int32_t size_vertex = sizeof(Vertext);
    int32_t VertexNum = m_WADDirectories[vertex_offset].LumpSize / size_vertex;

    Vertext vertex;
    int32_t NumLoad = 0;
    for (int32_t i = 0; i < VertexNum; ++i)
    {
        
        WADReader reader;
        reader.ReadVertex(m_WADData, m_WADDirectories[vertex_offset].LumpOffset + i* size_vertex, vertex);

        NewMap.AddVertex(vertex);
        NumLoad++;
    }

    return NumLoad;
}


int32_t WADLoader::ReadMapLinedef(Map& NewMap, int32_t linedef_offset) const
{
    if (strcmp(m_WADDirectories[linedef_offset].LumpName, WADLUMPINDEXNAME::LINEDEFS) != 0)
    {
        return false;
    }

    int32_t size_linedef = sizeof(Linedef);
    int32_t LinedefNum = m_WADDirectories[linedef_offset].LumpSize / size_linedef;

    Linedef linedef;
    int32_t NumLoad = 0;
    for (int32_t i = 0; i < LinedefNum; ++i)
    {
        WADReader reader;

        reader.ReadLinedef(m_WADData, m_WADDirectories[linedef_offset].LumpOffset + i * size_linedef, linedef);

        NewMap.AddLineDef(linedef);
        NumLoad++;
    }

    return NumLoad;
}


int32_t WADLoader::ReadMapThing(Map& NewMap, int32_t thing_offset) const
{
    if (strcmp(m_WADDirectories[thing_offset].LumpName, WADLUMPINDEXNAME::THINGS) != 0)
    {
        return false;
    }

    Thing thing;
    int32_t size_thing = sizeof(Thing);
    int32_t thing_num = m_WADDirectories[thing_offset].LumpSize / size_thing;
    int32_t NumLoad = 0;
    for (int32_t i = 0; i < thing_num; ++i)
    {
        WADReader reader;

        reader.ReadThing(m_WADData, m_WADDirectories[thing_offset].LumpOffset + i*size_thing, thing);

        NewMap.AddThing(thing);
        ++NumLoad;
    }

    return NumLoad;
}


int32_t WADLoader::ReadNode(Map& NewMap, int32_t node_offset) const
{
    if (strcmp(m_WADDirectories[node_offset].LumpName, WADLUMPINDEXNAME::NODES) != 0)
    {
        return false;
    }

    Node node;

    int32_t node_size = sizeof(Node);
    int32_t node_num = m_WADDirectories[node_offset].LumpSize / node_size;
    int32_t node_load = 0;

    for (int32_t i = 0; i < node_num; ++i)
    {
        WADReader reader;

        reader.ReadNode(m_WADData, m_WADDirectories[node_offset].LumpOffset + i*node_size, node);

        NewMap.AddNode(node);
        ++node_load;
    }

    return node_load;
}

