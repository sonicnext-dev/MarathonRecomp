#pragma once

#include "video.h"

GuestVertexDeclaration* CreateVertexDeclarationWithoutAddRef(D3DXBVERTEXELEMENT* vertexElements);
GuestVertexDeclaration* FindVertexDeclaration(XXH64_hash_t hash);
