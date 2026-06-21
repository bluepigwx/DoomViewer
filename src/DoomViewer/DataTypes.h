#pragma once

#include <cstdint>

struct Header
{
    char WADType[5];
    uint32_t DirectoryCount;
    uint32_t DirectoryOffset;
};

struct Directory
{
    uint32_t LumpOffset;
    uint32_t LumpSize;
    char LumpName[9];
};


enum EWADLUMPINDEX
{
    THINGS = 1,
    LINEDEFS,
    SIDEDEFS,
    VERTEXES,
    SEGS,
    SSECTORS,
    NODES,
    SECTORS,
    REJECT,
    BLOCKMAP,
    eCOUNT
};


namespace WADLUMPINDEXNAME
{
    inline constexpr const char* THINGS = "THINGS";
    inline constexpr const char* LINEDEFS = "LINEDEFS";
    inline constexpr const char* SIDEDEFS = "SIDEDEFS";
    inline constexpr const char* VERTEXES = "VERTEXES";
    inline constexpr const char* SEGS = "SEGS";
    inline constexpr const char* SSECTORS = "SSECTORS";
    inline constexpr const char* NODES = "NODES";
    inline constexpr const char* SECTORS = "SECTORS";
    inline constexpr const char* REJECT = "REJECT";
    inline constexpr const char* BLOCKMAP = "BLOCKMAP";
}


struct Vertext
{
    int16_t XPosition;
    int16_t YPosition;
};


struct Linedef
{
    uint16_t StartVertex;   // 线段起始点索引
    uint16_t EndVertex;   // 线段终点索引

    uint16_t Flags;
    uint16_t LineType;
    uint16_t SectorTag;
    int16_t RightSidedef;
    int16_t LeftSidedef;
};


struct Thing
{
    int16_t XPosition;
    int16_t YPosition;

    uint16_t Angle;
    uint16_t Type;
    uint16_t Flags;
};


struct Node
{
    int16_t XPartition;
    int16_t YPartition;
    int16_t ChangeXPartition;
    int16_t ChangeYPartition;

    int16_t RightBoxTop;
    int16_t RightBoxBottom;
    int16_t RightBoxLeft;
    int16_t RightBoxRight;

    int16_t LeftBoxTop;
    int16_t LeftBoxBottom;
    int16_t LeftBoxLeft;
    int16_t LeftBoxRight;

    int16_t RightChildID;
    int16_t LeftChildID;
};



const uint8_t MAX_PLAYER_INDEX = 4; // WAD中玩家的最大初始点

const uint8_t DIRECTORY_SIZE = 16;  // WAD中目录结构的大小offset=4byte, size=4byte, name=8byte

const uint16_t SUBSECTORIDENTIFIER = 0x8000; // WAD中bsp node 如果是子节点的标识位
