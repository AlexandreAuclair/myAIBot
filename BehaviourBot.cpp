#include "BehaviourBot.h"

cell *VerySmartGuy::getNpcCurrentCell(const STurnData &_turnData)
{
    auto npc = _turnData.npcInfoArray[mNpcIndex];
    auto result = mBlackboard->cellDetails->find(AxialCoord{npc.q, npc.r});

    // vérif
    if (result == mBlackboard->cellDetails->end())
        return nullptr;

    return &result->second;
}

//
// SOrder VerySmartGuy::RunTree(const STurnData& _turnData)
//{
//    SOrder o;
//    //o.npcUID == 0; /*TODO MOD FOR NPC ID*/
//    o.npcUID = _turnData.npcInfoArray[mNpcIndex].uid ; /*TODO MOD FOR NPC ID*/
//    cell* mNpcCell = getNpcCurrentCell(_turnData);
//
//    if (IsOnGlobalGoal())
//    {
//        mLogger->Log("This NPC is on a GlobalGoal");
//        o.orderType = EOrderType::Move;
//        o.direction = CENTER;
//        return o;
//    }
//    // NextBranch
//    bool doorBranch = true;
//
//    UpdateDoorIfNear(); // vérif avec Sam si ok ou s'il faut la mettre dans la boucle
//
//    while (doorBranch)
//    {
//        doorBranch = IsNearDoor();
//        doorBranch &= IsDoorClosed();
//        o.orderType = EOrderType::Interact;
//        o.direction = CENTER;
//        o.objectUID = 0; /*TODO MOD FOR DOOR ID*/
//        o.interactionType = EInteractionType::OpenDoor;
//        return o;
//    }
//    // NextBranch
//    bool onPressurePlateBranch = true;
//
//    UpdatePressurePlateIfNear(); // idem voir sam
//
//    while (onPressurePlateBranch)
//    {
//        onPressurePlateBranch = IsOnPressurePlate();
//        if (IsPressurePlateNeeded())
//        {
//            o.orderType = EOrderType::Move;
//            o.direction = CENTER;
//            return o;
//        }
//        if (IsNextTileFree())
//        {
//            // TODO GET NEXT TILE DATA FROM A*
//            o.orderType = EOrderType::Move;
//            o.direction = EHexCellDirection::E; /*TODO MOD FOR REAL NEXT DIRECTION*/
//            DoOccupyTile();
//            DoFreeTile();
//            return o;
//        }
//        o.orderType = EOrderType::Move;
//        o.direction = CENTER;
//        return o;
//    }
//    // NextBranch
//    bool pressurePlateNeededBranch = true;
//    while (pressurePlateNeededBranch)
//    {
//        pressurePlateNeededBranch = IsPressurePlateNeeded();
//        pressurePlateNeededBranch = IsNearPressurePlate();
//        /*TODO GET DIRECTION OF PRESSURE PLATE*/
//        o.orderType = EOrderType::Move;
//        o.direction = E;
//        return o;
//    }
//    // NextBranch
//    bool goalBranch = true;
//    while (goalBranch)
//    {
//        goalBranch = GlobalGoalFound();
//        if (KnowsPathToGlobalGoal())
//        {
//            if (IsNextTileFree())
//            {
//                // TODO GET NEXT TILE DATA FROM A*
//                o.orderType = EOrderType::Move;
//                o.direction = EHexCellDirection::E; /*TODO MOD FOR REAL NEXT DIRECTION*/
//                DoOccupyTile();
//                DoFreeTile();
//                return o;
//            }
//            o.orderType = EOrderType::Move;
//            o.direction = CENTER;
//            return o;
//        }
//        if (IsNextTileFree())
//        {
//            // TODO GET NEXT TILE DATA FROM A*
//            o.orderType = EOrderType::Move;
//            o.direction = EHexCellDirection::E; /*TODO MOD FOR REAL NEXT DIRECTION*/
//            DoOccupyTile();
//            DoFreeTile();
//            return o;
//        }
//        o.orderType = EOrderType::Move;
//        o.direction = CENTER;
//        return o;
//    }
//    // NextBranch
//    bool explorationBranch = true;
//    while (explorationBranch)
//    {
//        explorationBranch = !IsMapFullyExplored();
//        if (IsNextTileFree())
//        {
//            // TODO GET NEXT TILE DATA FROM A*
//            o.orderType = EOrderType::Move;
//            o.direction = EHexCellDirection::E; /*TODO MOD FOR REAL NEXT DIRECTION*/
//            DoOccupyTile();
//            DoFreeTile();
//            return o;
//        }
//        o.orderType = EOrderType::Move;
//        o.direction = CENTER;
//        return o;
//    }
//    // NextBranch
//    bool wallCheckBranch = true;
//    while (wallCheckBranch)
//    {
//        if (IsNextToWall())
//        {
//            if (!IsWallAlreadyChecked())
//            {
//                DoWallCheck();
//                o.orderType = EOrderType::Interact;
//                o.interactionType = EInteractionType::SearchHiddenDoor;
//                /*TODO MOD FOR REAL DOOR INFO*/
//                o.direction = E;
//                o.objectUID = 0;
//                return o;
//            }
//        }
//        if (IsNextTileFree())
//        {
//            // TODO GET NEXT TILE DATA FROM A*
//            o.orderType = EOrderType::Move;
//            o.direction = EHexCellDirection::E; /*TODO MOD FOR REAL NEXT DIRECTION*/
//            DoOccupyTile();
//            DoFreeTile();
//            return o;
//        }
//        o.orderType = EOrderType::Move;
//        o.direction = CENTER;
//        return o;
//    }
//}

/// @brief Vérifie si Agent est sur une case global goal
/// @return L'agent est sur une case glogal goal ou non
bool VerySmartGuy::IsOnGlobalGoal()
{
    return mNpcCell && mNpcCell->type == Goal;
}
/// @brief Vérifie si Agent a trouvé un global goal
/// @return L'agent a trouver un global goal ou non
bool VerySmartGuy::GlobalGoalFound()
{
    for (auto &[coord, c] : *mBlackboard->cellDetails)
    {
        if (c.type == Goal && !c.occupy)
            return true;
    }
    return false;
}
/// @brief Vérifie si Agent a* peut se rendre au global goal
/// @return L'agent sait comment se rendre au global goal ou non
bool VerySmartGuy::DoA_Star()
{
    A_star(mNpcCell, mGoalCell, mBlackboard->cellDetails);
    return true;
}

void VerySmartGuy::UpdateDoorIfNear()
{
    mNearDoorUID = -1;
    mNearDoorClosed = false;
    if (!mNpcCell)
        return;

    auto checkCell = [&](int q, int r) -> bool
    {
        for (auto &[uid, obj] : *mBlackboard->objectDetails)
        {
            if (obj.q != q || obj.r != r)
                continue;
            for (int k = 0; k < obj.typesSize; k++)
            {
                if (static_cast<EObjectType>(obj.types[k]) == Door)
                {
                    mNearDoorUID = uid;
                    mNearDoorClosed = (obj.states[k] == Closed);
                    return true; // trouvé
                }
            }
        }
        return false;
    };

    if (checkCell(mNpcCell->q, mNpcCell->r))
        return;
    for (auto *v : mNpcCell->voisins)
    {
        if (checkCell(v->q, v->r))
            return;
    }
}

/// @brief Vérifie si Agent détecte une porte fermée. DOIT ÊTRE EFFECTUER APRES ISNEARDOOR()
/// @return Si la porte déterte est fermée
bool VerySmartGuy::IsDoorClosed()
{
    return mNearDoorClosed;
}
/// @brief Vérifie si Agent est près d’une porte manuelle
/// @return Retourne si une porte manuelle est proche ou non
bool VerySmartGuy::IsNearDoor()
{
    return mNearDoorUID != -1;
}

void VerySmartGuy::UpdatePressurePlateIfNear()
{

    mNearPlateUID = -1;
    mOnPlate = false;
    if (!mNpcCell)
        return;

    auto checkCell = [&](int q, int r) -> bool
    {
        for (auto &[uid, obj] : *mBlackboard->objectDetails)
        {
            if (obj.q != q || obj.r != r)
                continue;
            for (int k = 0; k < obj.typesSize; k++)
            {
                if (static_cast<EObjectType>(obj.types[k]) == PressurePlate)
                {
                    mNearPlateUID = uid;
                    return true;
                }
            }
        }
        return false;
    };

    // la plaque est sur la case du NPC
    if (checkCell(mNpcCell->q, mNpcCell->r))
    {
        mOnPlate = true;
        return; // trouvée
    }

    // la plaque est sur une case adjacente
    for (auto *v : mNpcCell->voisins)
    {
        if (checkCell(v->q, v->r))
            return;
    }
}

/// @brief Vérifie si Agent est près d’une plaque de pression
/// @return Retourne si une plaque de pression est proche ou non
bool VerySmartGuy::IsNearPressurePlate()
{
    return mNearPlateUID != -1; // vrai sur la plaque ou à côté
}
/// @brief Vérifie si la position actuelle du NPC est sur une place de pression
/// @return Retourne si le NPC se trouve sur une plaque de pression ou non
bool VerySmartGuy::IsOnPressurePlate()
{
    return mOnPlate;
}
/// @brief Vérifie si un NPC a besoin d'une activation de plaque de pression
/// @return Retourne si il y a eu une demande d'activation pour une plaque de pression ou non
bool VerySmartGuy::IsPressurePlateNeeded()
{
    for (auto flag : mBlackboard->pressurePlateFlags)
    {
        if (flag.first != mNpcIndex)
        {
            return true;
        }
    };
    return false;
}
/// @brief Vérifie si la prochaine tuile est occupé
/// @return Retourne si la prochaine tuile est occupé ou non
bool VerySmartGuy::IsNextTileFree()
{
    mNextStep = nullptr;

    if (!mNpcCell)
        return false;

    for (auto *neighbor : mNpcCell->voisins)
    {
        if (!neighbor || neighbor->occupy)
            continue;

        bool blocked =
            std::find(mNpcCell->pasVoisins.begin(),
                      mNpcCell->pasVoisins.end(),
                      neighbor) != mNpcCell->pasVoisins.end() ||
            std::find(neighbor->pasVoisins.begin(),
                      neighbor->pasVoisins.end(),
                      mNpcCell) != neighbor->pasVoisins.end();

        if (blocked)
            continue;

        mNextStep = neighbor;
        return true;
    }

    return false;
}

// Mets à jour les états du cache indiquant s'il y a un mur à côté du npc corresp.
void VerySmartGuy::UpdateWallIfNear()
{
    mNextToWall = false;
    mWallDir = CENTER;
    mNearWallUID = -1;
    if (!mNpcCell)
        return;

    for (auto *v : mNpcCell->voisins)
    {
        bool blocked1 = std::find(mNpcCell->pasVoisins.begin(), mNpcCell->pasVoisins.end(), v) != mNpcCell->pasVoisins.end();
        bool blocked2 = std::find(v->pasVoisins.begin(), v->pasVoisins.end(), mNpcCell) != v->pasVoisins.end();
        if (!blocked1 && !blocked2)
            continue;

        int uid;
        if (HasObjectOfType(*mBlackboard->objectDetails, v->q, v->r, Door, &uid))
        {
            mNextToWall = true;
            mWallDir = GetDirectionFromAxial(AxialCoord{mNpcCell->q, mNpcCell->r}, AxialCoord{v->q, v->r});
            mNearWallUID = uid;
            return;
        }
    }
}

/// @brief Vérifie si l'agent est près d'un mur
/// @return Retourne si l'agent touche a un mur ou non
bool VerySmartGuy::IsNextToWall()
{
    return mNextToWall;
}
/// @brief Vérifie si le mur près de l'agent a déjà été vérifier pour une porte caché
/// @return Retourne si le mur doit être vérifier ou non
bool VerySmartGuy::IsWallAlreadyChecked()
{
    if (mNearWallUID == -1)
        return false;
    return mCheckedWalls.count(mNearWallUID) > 0;
}
/// @brief Envoie le NPC sur une tuile connue mais pas explorer selon l'euristique
/// @return Retourne si le NPC a réussi a explorer ou non
bool VerySmartGuy::DoCheckForGoal()
{
    return false;
}
bool VerySmartGuy::IsPressureFlagRaised()
{
    for (auto flag : mBlackboard->pressurePlateFlags)
    {
        if (flag.first == mNpcIndex)
        {
            return true;
        }
    }
    return false;
}
bool VerySmartGuy::DoRaisePressureFlag()
{
    mBlackboard->pressurePlateFlags.insert({mNpcIndex, true});
    return true;
}
bool VerySmartGuy::IsDoorConnectedTo()
{
    return IsDoorConnected(mNearDoorUID, mBlackboard->objectDetails);
}
/// @brief Envoie le NPC sur une tuile précise connue
/// @return Retourne si le NPC a réussi a se déplacer sur la tuile ou non
bool VerySmartGuy::DoMove()
{
    if (!mNpcCell || !mNextStep)
        return false;

    mPathDir = GetDirectionFromAxial(
        AxialCoord{mNpcCell->q, mNpcCell->r},
        AxialCoord{mNextStep->q, mNextStep->r});

    mOrder.orderType = Move;
    mOrder.direction = mPathDir;

    return true;
}
/// @brief Demande au NPC de rester sur place pendant ce tour
/// @return Retourne si le NPC a réussi a ne pas se déplacer ou non
bool VerySmartGuy::DoWait()
{
    mOrder.orderType = Move;
    mOrder.direction = CENTER;
    return true;
}
/// @brief Demande au NPC d'ouvrir la porte a proximité
/// @return Retourne si l'ouverture de la porte a réussi ou non
bool VerySmartGuy::DoOpenDoor()
{
    mOrder.orderType = Interact;
    mOrder.direction = CENTER;
    mOrder.objectUID = mNearDoorUID;
    mOrder.interactionType = OpenDoor;
    return true;
}
/// @brief Deamnde au NPC d'occuper une tuile dans le world state après son déplacement
/// @return Est-ce que l'occupation dans le world state a réussi ou non
bool VerySmartGuy::DoOccupyTile()
{
    if (!mNextStep)
        return false;
    mNextStep->occupy = true; // marque la case CIBLE comme occupée
    return true;
}
/// @brief Deamnde au NPC de libérer la tuire dans le world state apres son déplacement
/// @return Est-ce que le NPC a réussi a libérer sa tuile dans le world state ou non
bool VerySmartGuy::DoFreeTile()
{
    if (!mNpcCell)
        return false;
    mNpcCell->occupy = false; // libère la case de DÉPART
    return true;
}
/// @brief Demande au NPC de vérifier si le mur proche de lui est une porte
/// @return Est-ce que le NPC a réussi a vérifier le mur
bool VerySmartGuy::DoWallCheck()
{
    if (mNearWallUID == -1)
        return false;

    mCheckedWalls.insert(mNearWallUID);

    mOrder.orderType = Interact;
    mOrder.interactionType = SearchHiddenDoor;
    mOrder.direction = mWallDir;
    mOrder.objectUID = mNearWallUID;
    return true;
}

// ------ TREE -------------
VerySmartGuy::VerySmartGuy(Logger *log, Blackboard *blackboard, int npcIndex)
    : mLogger(log), mBlackboard(blackboard), mNpcIndex(npcIndex)
{
    BuildTree();
}

void VerySmartGuy::BuildTree()
{
    auto Cond = [this](bool (VerySmartGuy::*fn)())
    {
        return std::make_unique<ConditionNode>([this, fn]()
                                               { return (this->*fn)(); });
    };
    auto Act = [this](bool (VerySmartGuy::*fn)())
    {
        return std::make_unique<ActionNode>([this, fn]()
                                            { return (this->*fn)(); });
    };

    // Sous-arbre générique "avancer si possible, sinon attendre" — réutilisé 4 fois dans le graphe
    auto MoveOrWait = [&](bool useExplore)
    {
        return MakeSelector(
            MakeSequence(
                Cond(&VerySmartGuy::IsNextTileFree),
                useExplore ? Act(&VerySmartGuy::DoCheckForGoal) : Act(&VerySmartGuy::DoMove),
                Act(&VerySmartGuy::DoOccupyTile),
                Act(&VerySmartGuy::DoFreeTile)),
            Act(&VerySmartGuy::DoWait));
    };

    // Branche 1 : IsOnGoal?
    auto onGoalBranch = MakeSequence(
        Cond(&VerySmartGuy::IsOnGlobalGoal),
        Act(&VerySmartGuy::DoWait));

    // Branche 2 : porte — IsNearDoor? -> IsDoorClosed? -> OpenDoor
    auto doorBranch = MakeSequence(
        Cond(&VerySmartGuy::IsNearDoor),
        Cond(&VerySmartGuy::IsDoorClosed),
        MakeSelector(
            MakeSequence(MakeInverter(Cond(&VerySmartGuy::IsDoorConnectedTo)), Act(&VerySmartGuy::DoOpenDoor)),
            MakeSequence(
                MakeSelector(Cond(&VerySmartGuy::IsPressureFlagRaised), Act(&VerySmartGuy::DoRaisePressureFlag)),
                Act(&VerySmartGuy::DoWait))));

    // Branche 3 : sur la plaque — IsOnPressurePlate? -> [besoin? Wait : avancer]
    auto plateOnBranch = MakeSequence(
        Cond(&VerySmartGuy::IsOnPressurePlate),
        MakeSelector(
            MakeSequence(Cond(&VerySmartGuy::IsPressurePlateNeeded), Act(&VerySmartGuy::DoWait)),
            MoveOrWait(false)));

    // Branche 4 : chercher la plaque — IsPressurePlateNeeded? -> IsNearPressurePlate? -> avancer
    auto plateSeekBranch = MakeSequence(
        Cond(&VerySmartGuy::IsPressurePlateNeeded),
        Cond(&VerySmartGuy::IsNearPressurePlate),
        MoveOrWait(false));

    // Branche 5 : but connu — GlobalGoalFound? -> [chemin connu ? avancer : Wait]
    auto goalKnownBranch = MakeSequence(
        Cond(&VerySmartGuy::GlobalGoalFound),
        MakeSelector(
            MakeSequence(Cond(&VerySmartGuy::DoA_Star), MoveOrWait(false)),
            Act(&VerySmartGuy::DoWait)));

    // Branche 6 : exploration — !MapFullyExplored? -> avancer (Explore)
    auto exploreBranch = MakeSequence(
        MakeInverter(Cond(&VerySmartGuy::IsMapFullyExplored)), // correctif du point 2
        Act(DoCheckForGoal),
        MoveOrWait(true));

    // Branche 7 : mur — IsNextToWall? -> [!IsWallAlreadyChecked? -> CheckWall : avancer]
    auto wallBranch = MakeSequence(
        Cond(&VerySmartGuy::IsNextToWall),
        MakeSelector(
            MakeSequence(MakeInverter(Cond(&VerySmartGuy::IsWallAlreadyChecked)), Act(&VerySmartGuy::DoWallCheck)),
            MoveOrWait(false)));

    mRoot = MakeSelector(
        std::move(onGoalBranch),
        std::move(doorBranch),
        std::move(plateOnBranch),
        std::move(plateSeekBranch),
        std::move(goalKnownBranch),
        std::move(exploreBranch),
        std::move(wallBranch),
        Act(&VerySmartGuy::DoWait) // filet de sécurité : le Selector racine ne peut jamais échouer
    );
}

SOrder VerySmartGuy::RunTree(const STurnData &_turnData)
{
    mOrder = SOrder{};
    mOrder.npcUID = _turnData.npcInfoArray[mNpcIndex].uid;

    mNpcCell = getNpcCurrentCell(_turnData);
    // ComputeDoorContext();
    UpdateDoorIfNear();
    // ComputePlateContext();
    UpdatePressurePlateIfNear();
    // ... calcul de mGoalCell / mHasPath / mNextStep / mPathDir, comme avant ...
    UpdateWallIfNear();

    mRoot->Tick(); // parcourt l'arbre ; la première action exécutée remplit mOrder
    return mOrder;
}
