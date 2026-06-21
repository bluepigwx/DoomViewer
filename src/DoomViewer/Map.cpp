#include <SDL.h>

#include "Map.h"
#include "Player.h"

Map::Map(const std::string& Name)
    :m_Name(Name)
{

}


Map::~Map()
{
}


void Map::Init(SDL_Renderer* render)
{
    SDL_RenderGetLogicalSize(render, &m_RenderSizeX, &m_RenderSizeY);
    --m_RenderSizeX;
    --m_RenderSizeY;
}


void Map::AddVertex(const Vertext& vertex)
{
    m_Vertexs.push_back(vertex);

    if (vertex.XPosition < m_MinX)
    {
        m_MinX = vertex.XPosition;
    }
    
    if (vertex.XPosition > m_MaxX)
    {
        m_MaxX = vertex.XPosition;
    }

    if (vertex.YPosition < m_MinY)
    {
        m_MinY = vertex.YPosition;
    }

    if (vertex.YPosition > m_MaxY)
    {
        m_MaxY = vertex.YPosition;
    }
}


void Map::AddLineDef(const Linedef& ldef)
{
    m_Lindefs.push_back(ldef);
}

void Map::AddThing(const Thing& thing)
{
    m_Things.push_back(thing);
}

void Map::AddNode(const Node& node)
{
    m_Nodes.push_back(node);
}


void Map::RenderBSPNodes()
{
    R_RenderBSPNode((int32_t)m_Nodes.size()-1);
}


void Map::R_RenderBSPNode(int32_t NodeID)
{
    if (NodeID & SUBSECTORIDENTIFIER)
    {
        // subsector
        R_RenderSubsector(NodeID & (~SUBSECTORIDENTIFIER));
        return;
    }

    bool IsOnLeft = IsPointIsOnLeft(NodeID, m_pPlayer->XPosition, m_pPlayer->YPosition);
    if (IsOnLeft)
    {
        R_RenderBSPNode(m_Nodes[NodeID].LeftChildID); // 玩家侧
        R_RenderBSPNode(m_Nodes[NodeID].RightChildID); // 玩家对面侧
    }
    else
    {
        R_RenderBSPNode(m_Nodes[NodeID].RightChildID);  // 玩家侧
        R_RenderBSPNode(m_Nodes[NodeID].LeftChildID); // 玩家对面侧
    }
}


void Map::R_RenderSubsector(int32_t SubSectorID)
{

}


void Map::StepDebugNodeID()
{
    if (DebugNodeID == -1)
    {
        // 初始化为根节点
        DebugNodeID = (int32_t)m_Nodes.size() - 1;
        return;
    }

    if (DebugNodeID & SUBSECTORIDENTIFIER)
    {
        DebugNodeID = -1;
        return;
    }

    bool IsOnLeft = IsPointIsOnLeft(DebugNodeID, m_pPlayer->XPosition, m_pPlayer->YPosition);
    if (IsOnLeft)
    {
        DebugNodeID = m_Nodes[DebugNodeID].LeftChildID;
    }
    else
    {
        DebugNodeID = m_Nodes[DebugNodeID].RightChildID;
    }
}


void Map::RenderAutoMap(SDL_Renderer* render)
{
    // 白色线框地图///////////////////////////
    SDL_SetRenderDrawColor(render, 0xff, 0xff, 0xff, 0xff);

    for (auto line : m_Lindefs)
    {
        Vertext& start = m_Vertexs[line.StartVertex];
        Vertext& end = m_Vertexs[line.EndVertex];

        SDL_RenderDrawLine(render,
            MapXtoAutoMap(start.XPosition),
            MapYtoAutoMap(start.YPosition),
            MapXtoAutoMap(end.XPosition),
            MapYtoAutoMap(end.YPosition)
            );
    }

    // 红色画玩家//////////////////////////////
    SDL_SetRenderDrawColor(render, 0xff, 0, 0, 0xff);

    const int32_t px = MapXtoAutoMap(m_pPlayer->XPosition);
    const int32_t py = MapYtoAutoMap(m_pPlayer->YPosition);

    SDL_Rect player;
    player.w = 6;
    player.h = 6;
    player.x = px - player.w / 2;   // 以玩家坐标为矩形中心
    player.y = py - player.h / 2;
    SDL_RenderFillRect(render, &player);

    // BSP Node /////////////////////////////
    if (DebugNodeID != -1)
    {
        if (DebugNodeID & SUBSECTORIDENTIFIER)
        {
            DebugNodeID = -1;
            return;
        }

        Node& node = m_Nodes[DebugNodeID];

        // 画左包围盒
        SDL_Rect RightRect = {
            MapXtoAutoMap(node.RightBoxLeft),
            MapYtoAutoMap(node.RightBoxTop),
            MapXtoAutoMap(node.RightBoxRight) - MapXtoAutoMap(node.RightBoxLeft) + 1,
            MapYtoAutoMap(node.RightBoxBottom) - MapYtoAutoMap(node.RightBoxTop) + 1
        };

        SDL_SetRenderDrawColor(render, 0, 0xff, 0, 0);
        SDL_RenderDrawRect(render, &RightRect);

        // 画右包围盒
        SDL_Rect LeftRect = {
            MapXtoAutoMap(node.LeftBoxLeft),
            MapYtoAutoMap(node.LeftBoxTop),
            MapXtoAutoMap(node.LeftBoxRight) - MapXtoAutoMap(node.LeftBoxLeft) + 1,
            MapYtoAutoMap(node.LeftBoxBottom) - MapYtoAutoMap(node.LeftBoxTop) + 1
        };

        SDL_SetRenderDrawColor(render, 0xff, 0, 0, 0);
        SDL_RenderDrawRect(render, &LeftRect);

        // 画分割线
        SDL_SetRenderDrawColor(render, 0, 0, 0xff, 0);
        SDL_RenderDrawLine(render,
            MapXtoAutoMap(node.XPartition),
            MapYtoAutoMap(node.YPartition),
            MapXtoAutoMap(node.XPartition + node.ChangeXPartition),
            MapYtoAutoMap(node.YPartition + node.ChangeYPartition)
        );
    }
}