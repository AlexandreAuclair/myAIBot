#pragma once
#include "Logger.h"
// #include "Globals.h"
// #include "cell.h"
#include <unordered_map>
#include <unordered_set>
#include "TurnData.h"
#include "BehaviourTree.h"
#include "utilities.h"

struct Blackboard
{
    std::unordered_map<AxialCoord, cell, AxialCoordHash> *cellDetails = nullptr;
    std::unordered_map<int, SObjectInfo> *objectDetails = nullptr;
    std::unordered_map<int, cell *> *goalByUID = nullptr;
    std::unordered_map<int, bool> pressurePlateFlags;
};

class VerySmartGuy
{
public:
    VerySmartGuy(Logger *log, Blackboard *blackboard, int npcIndex); // index dans _turnData.npcInfoArray[i]. a voir pr remplacer avec npcUID
    /*: mLogger(log), mBlackboard(blackboard), mNpcIndex(npcIndex) {
}*/

    SOrder RunTree(const STurnData &_turnData);

    //SOrder RunTree();
    bool IsOnGlobalGoal();
    bool GlobalGoalFound();
    bool DoA_Star();
    bool IsDoorClosed();
    bool IsNearDoor();
    bool IsNearPressurePlate();
    bool IsOnPressurePlate();
    bool IsPressurePlateNeeded();
    bool IsNextTileFree();
    bool IsNextToWall();
    bool IsWallAlreadyChecked();
    bool IsMapFullyExplored();
    bool DoMove();
    bool DoWait();
    bool DoOpenDoor();
    bool DoOccupyTile();
    bool DoFreeTile();
    bool DoWallCheck();
    bool DoCheckForGoal();
    bool IsPressureFlagRaised();
    bool DoRaisePressureFlag();
    bool IsDoorConnectedTo();

    cell *getNpcCurrentCell(const STurnData &_turnData);

    int mNpcIndex;

protected:
    Logger *mLogger;

private:
    Blackboard *mBlackboard;

    //--------- TREE -------
    void BuildTree(); // construit mRoot une seule fois, dans le constructeur

    std::unique_ptr<BTNode> mRoot;
    SOrder mOrder{}; // l'arbre �crit dedans via les actions, RunTree le renvoie � la fin

    // --- Cache ---
    cell *mNpcCell = nullptr;
    cell *mGoalCell = nullptr;
    bool mHasPath = false;
    cell *mNextStep = nullptr;
    EHexCellDirection mPathDir = CENTER;

    // traitement doors
    bool mNearDoorClosed = false;
    int mNearDoorUID = -1;
    void UpdateDoorIfNear();

    // traitement plates
    bool mOnPlate = false;
    int mNearPlateUID = -1;
    void UpdatePressurePlateIfNear();

    // traitement Walls
    bool mNextToWall = false;
    EHexCellDirection mWallDir = CENTER;
    int mNearWallUID = -1;

    void UpdateWallIfNear();

    std::unordered_set<int> mCheckedWalls; // uids des murs d�j� v�rifi�s par CE NPC
};