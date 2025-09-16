#include <vector>
#include <cmath>
#include "types.h"
#pragma once

using namespace std;

struct mat4 {


    float data[4][4]  = { {0.0f,0.0f,0.0f},
                          {0.0f,0.0f,0.0f},
                          {0.0f,0.0f,0.0f},
                          {0.0f,0.0f,0.0f},
    };

    mat4(float num) {
        for(int i = 0; i < 4; ++i)
            data[i][i] = num;
    }

    mat4(){};

    float* operator[](int x) {
        return data[x];
    }

mat4 operator*(mat4& m) {
    mat4 result;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) 
            for (int k = 0; k < 4; ++k)
                result[i][j] += data[i][k] * m[k][j];
    return result;
}


static mat4 rotateX(float theta_rad) {
    mat4 mat(1.0f);
    float _cos = cosf(theta_rad);
    float _sin = sinf(theta_rad);

    mat[1][1] = _cos;
    mat[2][1] = -_sin;
    mat[1][2] = _sin;
    mat[2][2] = _cos;
    return mat;
}

static mat4 rotateY(float theta_rad) {
    mat4 mat(1.0f);
    float _cos = cosf(theta_rad);
    float _sin = sinf(theta_rad);

    mat[0][0] = _cos;
    mat[2][0] = -_sin;
    mat[0][2] = _sin;
    mat[2][2] = _cos;
    return mat;
}


static mat4 rotateZ(float theta_rad) {
    mat4 mat(1.0f);
    float _cos = cosf(theta_rad);
    float _sin = sinf(theta_rad);

    mat[0][0] = _cos;
    mat[1][0] = -_sin;
    mat[0][1] = _sin;
    mat[1][1] = _cos;
    return mat;
}



static mat4 scale(float x, float y, float z, const mat4& _mat = mat4(1.0f)) {
    mat4 mat = _mat;
    mat[0][0] = x;
    mat[1][1] = y;
    mat[2][2] = z;
    return mat;

}

static mat4 translate(float x, float y, float z) {

    mat4 mat(1.0f);
    mat[3][0] = x;
    mat[3][1] = y;
    mat[3][2] = z;
    return mat;

}

};

struct v2 {

    float x = 0;
    float y = 0;
};

struct v3 {

    float x = 0;
    float y = 0;
    float z = 0;

    void operator=(float * val) {
        x = val[0];
        y = val[1];
        z = val[2];
    }

    void operator=(v3 v) {
        x = v.x;
        y = v.y;
        z = v.z;
    }

    v3 operator*(mat4& m) {

        v3 result;

        result.x = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
        result.y = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
        result.z = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
        float  w = x * m[0][3] + y * m[1][3] + z * m[2][3] + m[3][3];

        if(w!=0.0f)
            {
                result.x/=w;
                result.y/=w;
                result.z/=w;
            }

        return result;

    }
};


struct quat {

    float x = 0;
    float y = 0;
    float z = 0;
    float w = 1;
};





struct Vertex {

//   u8 color = 0xff;
    v3 pos = {0,0,0};
  //  v3 norm = {0,0,0};
    Vertex(v3 pos) : pos(pos) {}
    Vertex() {}

    Vertex operator*(mat4 mat) {
        pos = pos*mat;
        return *this;
        
    }

};

struct Mesh {

    vector<Vertex> verts;
    vector<int> faces;
    u8 color = -1;

};