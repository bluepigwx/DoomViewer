#pragma once

#include <cstdint>

#include "DataTypes.h"

class WADReader
{
public:
    WADReader();
    ~WADReader();

    void ReadHeaderData(const uint8_t *pWADData, int offset, Header &header);
    void ReadDirectoryData(const uint8_t *pWADData, int offset, Directory &directory);
    void ReadVertex(const uint8_t* pWADData, int32_t offset, Vertext& vertex);
    void ReadLinedef(const uint8_t* PWADData, int32_t offset, Linedef& linedef);
    void ReadThing(const uint8_t* pData, int32_t offset, Thing& thing);
    void ReadNode(const uint8_t* pData, int32_t offset, Node& node);

protected:
    uint16_t Read2Bytes(const uint8_t *pWADData, int offset);
    uint32_t Read4Bytes(const uint8_t *pWADData, int offset);
};
