#include "GameShared.h"

namespace GameShared
{
	Hand hand;
	std::vector<Cable> cables;
    std::vector<Enemy*> enemies;
    std::vector<EnemySpawner*> enemySpawners;



	//Helpers for the bezier cable drawing code. These are called by Hand::UpdateCableShooting() and Hand::DrawCable().
    float Cross2D(Vector3 a, Vector3 p, Vector3 b)
    {
        return (p.x - a.x) * (b.z - p.z) - (p.z - a.z) * (b.x - p.x);
    }
    bool FindBlockingCorner(Vector3 a, Vector3 b, float edgeOffset, CableBend& out)
    {
        Vector2 a2 = { a.x, a.z }, b2 = { b.x, b.z };
        float len2D = Vector2Distance(a2, b2);
        if (len2D < 0.001f) return false;

        float wallH = Shared::ToWorld({ 0, (float)Shared::globalWallHeight, 0 }).y
            - Shared::ToWorld({ 0, 0, 0 }).y;

        float bestT = FLT_MAX;
        bool found = false;

        for (auto& wall : Shared::walls)
        {
            float y0 = wall->floor * Shared::globalWallHeight;
            Vector3 w0 = Shared::ToWorld({ wall->startPos.x, y0, wall->startPos.y });
            Vector3 w1 = Shared::ToWorld({ wall->endPos.x,   y0, wall->endPos.y });

            Vector2 w02 = { w0.x, w0.z }, w12 = { w1.x, w1.z }, hit;
            if (!CheckCollisionLines(a2, b2, w02, w12, &hit)) continue;

            float t = Vector2Distance(a2, hit) / len2D;
            float yHit = Lerp(a.y, b.y, t);
            if (yHit < w0.y || yHit > w0.y + wallH) continue;   // passes over/under
            if (t >= bestT) continue;                           // nearest wall only
            bestT = t;

            // Closer corner (decided once, then stored, so it can't flip later)
            float d0 = Vector2Distance(a2, w02) + Vector2Distance(w02, b2);
            float d1 = Vector2Distance(a2, w12) + Vector2Distance(w12, b2);
            Vector3 corner = (d0 < d1) ? w0 : w1;
            Vector3 other = (d0 < d1) ? w1 : w0;

            // Push outward, away from the inside of the turn
            Vector3 aFlat = { a.x, corner.y, a.z };
            Vector3 bFlat = { b.x, corner.y, b.z };
            Vector3 toA = Vector3Normalize(Vector3Subtract(aFlat, corner));
            Vector3 toB = Vector3Normalize(Vector3Subtract(bFlat, corner));
            Vector3 outward = Vector3Negate(Vector3Add(toA, toB));
            if (Vector3Length(outward) < 0.001f)
                outward = Vector3Subtract(corner, other);
            outward = Vector3Normalize(outward);

            out.pos = Vector3Add(corner, Vector3Scale(outward, edgeOffset));
            out.pos.y = yHit;
            out.side = (Cross2D(a, out.pos, b) >= 0.0f) ? 1.0f : -1.0f;
            found = true;
        }
        return found;
    }
    void UpdateBends(Vector3 start, Vector3 end, std::vector<CableBend>& bends, float edgeOffset, int maxBends)
    {
        // 1. Unwrap: remove any bend whose turn direction has reversed
        bool changed = true;
        while (changed)
        {
            changed = false;
            for (int i = (int)bends.size() - 1; i >= 0; i--)
            {
                Vector3 prev = (i == 0) ? start : bends[i - 1].pos;
                Vector3 next = (i + 1 == (int)bends.size()) ? end : bends[i + 1].pos;

                if (Cross2D(prev, bends[i].pos, next) * bends[i].side <= 0.0f)
                {
                    bends.erase(bends.begin() + i);
                    changed = true;
                }
            }
        }

        // 2. Wrap: insert a bend into any blocked segment (repeat for multiple corners)
        for (int guard = 0; guard < maxBends; guard++)
        {
            bool added = false;
            for (size_t k = 0; k <= bends.size(); k++)
            {
                Vector3 a = (k == 0) ? start : bends[k - 1].pos;
                Vector3 b = (k == bends.size()) ? end : bends[k].pos;

                CableBend nb;
                if (FindBlockingCorner(a, b, edgeOffset, nb))
                {
                    bends.insert(bends.begin() + k, nb);
                    added = true;
                    break;
                }
            }
            if (!added) break;
        }
    }
    void DrawBezier(Vector3 start, Vector3 end, const std::vector<CableBend>& bends, float radius, Color color, int segments, float cornerRadius)
    {
        std::vector<Vector3> pts;
        pts.push_back(start);
        for (auto& b : bends) pts.push_back(b.pos);
        pts.push_back(end);

        Vector3 cursor = pts[0];
        for (size_t i = 1; i + 1 < pts.size(); i++)
        {
            Vector3 prevPt = pts[i - 1], hitPoint = pts[i], nextPt = pts[i + 1];

            float tIn = fminf(cornerRadius / fmaxf(Vector3Distance(hitPoint, prevPt), 0.001f), 0.45f);
            float tOut = fminf(cornerRadius / fmaxf(Vector3Distance(hitPoint, nextPt), 0.001f), 0.45f);

            Vector3 p1 = Vector3Lerp(hitPoint, prevPt, tIn);
            Vector3 p2 = Vector3Lerp(hitPoint, nextPt, tOut);

            // Control point so the curve's apex passes through hitPoint
            Vector3 chordMid = Vector3Scale(Vector3Add(p1, p2), 0.5f);
            Vector3 control = Vector3Add(hitPoint, Vector3Subtract(hitPoint, chordMid));

            DrawCylinderEx(cursor, p1, radius, radius, 6, color);

            Vector3 prev = p1;
            for (int s = 1; s <= segments; s++)
            {
                float t = (float)s / segments;
                float u = 1.0f - t;
                Vector3 point = Vector3Add(
                    Vector3Add(Vector3Scale(p1, u * u),
                        Vector3Scale(control, 2.0f * u * t)),
                    Vector3Scale(p2, t * t));
                DrawCylinderEx(prev, point, radius, radius, 6, color);
                prev = point;
            }
            cursor = p2;
        }

        DrawCylinderEx(cursor, end, radius, radius, 6, color);
    }

};