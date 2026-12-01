#pragma once

#include "Globals.h"
#include <string>
#include "cell.h"
#include <list>

const int directions[6][2] =
	{
		{0, -1},
		{-1, 0},
		{-1, 1},
		{0, 1},
		{1, 0},
		{1, -1}};

/* debug pour les log */
inline std::string EHexCellDirection2String(EHexCellDirection d)
{
	switch (d)
	{
	case NE:
		return "NE";
	case NW:
		return "NW";
	case SE:
		return "SE";
	case SW:
		return "SW";
	case E:
		return "E";
	case W:
		return "W";
	case CENTER:
		return "CENTER";
	default:
		return "";
	}
}

/* debug pour les log */
inline std::string EHexCellType2String(EHexCellType t)
{
	switch (t)
	{
	case Goal:
		return "Goal";
	case Forbidden:
		return "Forbidden";
	case Default:
		return "Default";
	default:
		return " ";
	}
}

inline std::string EObjectType2String(EObjectType t)
{
	switch (t)
	{
	case Wall:
		return "Wall";
	case Window:
		return "Window";
	case Door:
		return "Door";
	case PressurePlate:
		return "PressurePlate";
	default:
		return "";
	}
}

// get dir

inline EHexCellDirection GetDirectionFromAxial(const AxialCoord &from, const AxialCoord &to)
{
	int dq = to.q - from.q;
	int dr = to.r - from.r;

	if (dq == 0 && dr == 0)
		return CENTER;

	if (dq == -1 && dr == 0)
		return NW;

	if (dq == 1 && dr == 0)
		return SE;

	if (dq == 0 && dr == -1)
		return W;

	if (dq == 0 && dr == 1)
		return E;

	if (dq == 1 && dr == -1)
		return SW;

	if (dq == -1 && dr == 1)
		return NE;

	return CENTER;
}

/* quand je d�roule mon A* j'ai besoin de savoir de quel direction cette cell vient */
inline EHexCellDirection GetDirection(cell *from, cell *to)
{
	int dq = to->q - from->q;
	int dr = to->r - from->r;

	if (dq == 0 && dr == 0)
		return CENTER;

	if (dq == -1 && dr == 0)
		return NW;

	if (dq == 1 && dr == 0)
		return SE;

	if (dq == 0 && dr == -1)
		return W;

	if (dq == 0 && dr == 1)
		return E;

	if (dq == 1 && dr == -1)
		return SW;

	if (dq == -1 && dr == 1)
		return NE;

	return CENTER;
}

inline bool HasObjectOfType(
	const std::unordered_map<int, SObjectInfo> &objectDetails,
	int q, int r, EObjectType wantedType, int *outUID = nullptr)
{
	for (auto &[uid, obj] : objectDetails)
	{
		if (obj.q == q && obj.r == r)
		{
			for (int k = 0; k < obj.typesSize; k++)
			{
				if (static_cast<EObjectType>(obj.types[k]) == wantedType)
				{
					if (outUID)
						*outUID = uid;
					return true;
				}
			}
		}
	}
	return false;
}

/* algorithme de recherche de chemin le plus rapide */
inline void A_starGaming(cell *start, cell *goal, std::unordered_map<AxialCoord, cell, AxialCoordHash> *cellDetails)
{
	// pour chaque cell dans le worldState on prend des valeur de d�part
	for (auto &cell : *cellDetails)
	{
		cell.second.globalGoal = INFINITY;
		cell.second.localGoal = INFINITY;
		cell.second.visited = false;
		cell.second.parent = nullptr;
	}

	// petit fonction lambda pour avoir la distance manathan d'une cell
	auto distance = [](cell *a, cell *b)
	{
		int dq = a->q - b->q;
		int dr = a->r - b->r;

		return (float)(abs(dq) +
					   abs(dr) +
					   abs(dq + dr)) /
			   2.0f;
	};

	cell *currentCell = start;
	start->localGoal = 0.0f;
	goal->globalGoal = distance(start, goal);
	std::list<cell *> listNotTestedCells;
	listNotTestedCells.push_back(start);

	// pour chaque cell de la list qui n'est pas le but qu'on cherche on va les sorter selon leur heuristic
	while (!listNotTestedCells.empty() && currentCell != goal)
	{
		listNotTestedCells.sort([](const cell *lhs, const cell *rhs)
								{ return lhs->globalGoal < rhs->globalGoal; });

		while (!listNotTestedCells.empty() && listNotTestedCells.front()->visited)
			listNotTestedCells.pop_front();

		if (listNotTestedCells.empty())
			break;

		currentCell = listNotTestedCells.front();
		currentCell->visited = true;

		// on va regarder dans les voisins
		for (auto cellVoisin : currentCell->voisins)
		{
			if (cellVoisin->visited)
				continue;

			if (cellVoisin->obstacle)
				continue;

			// on rejette les cell qui sont mur�
			bool isBlockedFromHere = std::find(currentCell->pasVoisins.begin(), currentCell->pasVoisins.end(), cellVoisin) != currentCell->pasVoisins.end();
			bool isBlockedFromThere = std::find(cellVoisin->pasVoisins.begin(), cellVoisin->pasVoisins.end(), currentCell) != cellVoisin->pasVoisins.end();

			if (isBlockedFromHere || isBlockedFromThere)
				continue;

			float possiblyLowerGoal =
				currentCell->localGoal +
				distance(currentCell, cellVoisin);

			if (possiblyLowerGoal < cellVoisin->localGoal)
			{
				cellVoisin->parent = currentCell;

				cellVoisin->localGoal = possiblyLowerGoal;

				cellVoisin->globalGoal =
					cellVoisin->localGoal +
					distance(cellVoisin, goal);

				listNotTestedCells.push_back(cellVoisin); // on ajoute a la list des non test�
			}
		}
	}
}

inline bool IsDoorConnected(int id, std::unordered_map<int, SObjectInfo> *objectDetails)
{
	auto gaming = objectDetails->find(id);

	if (gaming == objectDetails->end())
	{
		return false;
	}
	return gaming->second.connectedToSize > 0;
}