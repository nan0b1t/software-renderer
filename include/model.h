#ifndef MODEL_H
#define MODEL_H
#include "vertex.h"
#include <stdint.h>
#include <stdint.h>

typedef struct {
    Vertex* verticies;
    int64_t numVerticies;
} Model;

void getModel(Model* model, int64_t numVerticies);
void killModel(Model* model);
void setVertex(Model* model, int index, Vertex vertex);
void addVertex(Model* model, Vertex vertex);

#endif
