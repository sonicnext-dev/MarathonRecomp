#pragma once

#include "Marathon.inl"

namespace Sonicteam::SoX::Math
{
    class Matrix4x4
    {
    public:
        be<float> M[4][4]{};

        Matrix4x4() = default;

        Matrix4x4(const Matrix4x4& in_rOther)
        {
            for (int i = 0; i < 4; i++)
            {
                for (int j = 0; j < 4; j++)
                    M[i][j] = in_rOther.M[i][j];
            }
        }

        static Matrix4x4 MakeScale(float in_scale)
        {
            Matrix4x4 result{};

            for (int i = 0; i < 3; i++)
            {
                result.M[0][i] = in_scale;
                result.M[1][i] = in_scale;
                result.M[2][i] = in_scale;
            }

            return result;
        }

        Matrix4x4& Scale(float in_scale)
        {
            for (int i = 0; i < 3; i++)
            {
                M[0][i] = M[0][i] * in_scale;
                M[1][i] = M[1][i] * in_scale;
                M[2][i] = M[2][i] * in_scale;
            }

            return *this;
        }

        Matrix4x4 operator*(const Matrix4x4& in_rOther)
        {
            Matrix4x4 result{};

            for (int i = 0; i < 4; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    result.M[i][j] = 0.0f;

                    for (int k = 0; k < 4; k++)
                        result.M[i][j] = result.M[i][j] + (M[i][k] * in_rOther.M[k][j]);
                }
            }

            return result;
        }

        Matrix4x4& operator*=(const Matrix4x4& in_rOther)
        {
            return *this = *this * in_rOther;
        }
    };

    MARATHON_ASSERT_OFFSETOF(Matrix4x4, M, 0x00);
    MARATHON_ASSERT_SIZEOF(Matrix4x4, 0x40);
}
