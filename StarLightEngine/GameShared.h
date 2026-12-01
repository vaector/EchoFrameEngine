#pragma once
#include "Hand.h"
#include  "Cable.h"

namespace GameShared
{
	extern Hand hand;
	extern std::vector<Cable> cables;



	//Helpers for the bezier cable drawing code. These are called by Hand::UpdateCableShooting() and Hand::DrawCable().
	extern float Cross2D(Vector3 a, Vector3 p, Vector3 b);// Turn direction at p when going a -> p -> b (XZ plane)
	extern bool FindBlockingCorner(Vector3 a, Vector3 b, float edgeOffset, CableBend& out);// Finds the nearest wall blocking a->b and returns the bend point just past its closer corner.
	extern void UpdateBends(Vector3 start, Vector3 end, std::vector<CableBend>& bends, float edgeOffset = 0.25f, int maxBends = 16); //Adds bends when walls block a segment, removes them when the cable swings back around the corner.
	extern void DrawBezier(Vector3 start, Vector3 end, const std::vector<CableBend>& bends, float radius = 0.25f, Color color = RED, int segments = 12, float cornerRadius = 0.4f);// Draws start -> bends -> end with rounded corners.
};

