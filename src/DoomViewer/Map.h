#pragma once

#include <string>
#include "DataTypes.h"
#include <vector>

struct SDL_Renderer;

class Map
{
public:
    Map(const std::string& Name);
    ~Map();

    const std::string GetName() const { return m_Name; }

    void Init(SDL_Renderer* render);

    void AddVertex(const Vertext& vertex);
    void AddLineDef(const Linedef& ldef);
    void AddThing(const Thing& thing);
    void AddNode(const Node& node);

    inline void Reset()
    {
        m_Vertexs.clear();
        m_Lindefs.clear();
        m_Things.clear();
        m_Nodes.clear();
    }

    void RenderAutoMap(SDL_Renderer* render);

    void RenderBSPNodes();

    const std::vector<Thing>& GetThings() const { return m_Things;}

    inline int32_t MapXtoAutoMap(int32_t x)
    {
        int32_t xshift = -m_MinX;
        int32_t ret = (x + xshift) / SCALE_FACTOR;
        return ret;
    }

    inline int32_t MapYtoAutoMap(int32_t y)
    {
        int32_t yshift = -m_MinY;
        int32_t ret = m_RenderSizeY - (y + yshift) / SCALE_FACTOR;
        return ret;
    }

    class Player* m_pPlayer;

    void StepDebugNodeID();

private:
    void R_RenderBSPNode(int32_t NodeID);

    void R_RenderSubsector(int32_t SubSectorID);

    // 判断指定点是否在Node分割线的左边
    inline bool IsPointIsOnLeft(int32_t NodeID, int32_t x, int32_t y) const
    {
        int32_t dx = x - m_Nodes[NodeID].XPartition;
        int32_t dy = y - m_Nodes[NodeID].YPartition;

        return (((dx * m_Nodes[NodeID].ChangeYPartition) - (dy * m_Nodes[NodeID].ChangeXPartition)) <= 0);
    }

private:
    std::string m_Name;
    std::vector<Vertext> m_Vertexs;
    std::vector<Linedef> m_Lindefs;
    std::vector<Thing> m_Things;
    std::vector<Node> m_Nodes;

    int32_t m_MinX = INT_MAX;
    int32_t m_MaxX = INT_MIN;
    int32_t m_MinY = INT_MAX;
    int32_t m_MaxY = INT_MIN;

    int32_t m_RenderSizeX;
    int32_t m_RenderSizeY;

    const int32_t SCALE_FACTOR = 5;

    int32_t DebugNodeID = -1;
};