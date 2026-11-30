#pragma once

#include "Globals.h"
#include <string>
#include "cell.h"

const int directions[6][2] =
{
	{ 0, -1},
	{-1,  0},
	{-1,  1},
	{ 0,  1},
	{ 1,  0},
	{ 1, -1}
};

/* debug pour les log */
inline  std::string EHexCellDirection2String(EHexCellDirection d) {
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
inline std::string EHexCellType2String(EHexCellType t) {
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

inline std::string EObjectType2String(EObjectType t) {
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
		return  "";
	}
}


// get dir

inline EHexCellDirection GetDirectionFromAxial(const AxialCoord& from, const AxialCoord& to)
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

/* quand je déroule mon A* j'ai besoin de savoir de quel direction cette cell vient */
inline EHexCellDirection GetDirection(cell* from, cell* to)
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
	const std::unordered_map<int, SObjectInfo>& objectDetails,
	int q, int r, EObjectType wantedType, int* outUID = nullptr)
{
	for (auto& [uid, obj] : objectDetails) {
		if (obj.q == q && obj.r == r) {
			for (int k = 0; k < obj.typesSize; k++) {
				if (static_cast<EObjectType>(obj.types[k]) == wantedType) {
					if (outUID) *outUID = uid;
					return true;
				}
			}
		}
	}
	return false;
}