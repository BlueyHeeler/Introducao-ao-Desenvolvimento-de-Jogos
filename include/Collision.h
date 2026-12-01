#ifndef COLLISION_H
#define COLLISION_H

#include "Rect.h"
#include "Vec2.h"
#include <algorithm>
#include <cmath>

class Collision {
public:
    // Observação: IsColliding espera ângulos em radianos!
    static inline bool IsColliding(Rect& a, Rect& b, float angleOfA, float angleOfB) {
        Vec2 A[] = { Vec2(a.x, a.y + a.h),
                     Vec2(a.x + a.w, a.y + a.h),
                     Vec2(a.x + a.w, a.y),
                     Vec2(a.x, a.y)
                   };
        Vec2 B[] = { Vec2(b.x, b.y + b.h),
                     Vec2(b.x + b.w, b.y + b.h),
                     Vec2(b.x + b.w, b.y),
                     Vec2(b.x, b.y)
                   };

        for (auto& v : A) {
            v = Rotate(v - a.Center(), angleOfA) + a.Center();
        }

        for (auto& v : B) {
            v = Rotate(v - b.Center(), angleOfB) + b.Center();
        }

        Vec2 axes[] = { Norm(A[0] - A[1]), Norm(A[1] - A[2]), Norm(B[0] - B[1]), Norm(B[1] - B[2]) };

        for (auto& axis : axes) {
            float P[4];

            for (int i = 0; i < 4; ++i) P[i] = Dot(A[i], axis);

            float minA = *std::min_element(P, P + 4);
            float maxA = *std::max_element(P, P + 4);

            for (int i = 0; i < 4; ++i) P[i] = Dot(B[i], axis);

            float minB = *std::min_element(P, P + 4);
            float maxB = *std::max_element(P, P + 4);

            if (maxA < minB || minA > maxB)
                return false;
        }

        return true;
    }

private:
    static inline float Mag(const Vec2& p) {
        return std::sqrt(p.x * p.x + p.y * p.y);
    }

    static inline Vec2 Norm(const Vec2& p) {
        float m = Mag(p);
        if (m == 0.0f) return Vec2(0.0f, 0.0f);
        return p * (1.f / m);
    }

    static inline float Dot(const Vec2& a, const Vec2& b) {
        return a.x * b.x + a.y * b.y;
    }

    static inline Vec2 Rotate(const Vec2& p, float angle) {
        float cs = std::cos(angle), sn = std::sin(angle);
        return Vec2(p.x * cs - p.y * sn, p.x * sn + p.y * cs);
    }
};

#endif // COLLISION_H
