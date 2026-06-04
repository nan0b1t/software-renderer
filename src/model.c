#include "model.h"
#include "vertex.h"
#include <stdlib.h>

void getModel(Model* model, int64_t numVerticies) {
   model->numVerticies = numVerticies;
   model->verticies = malloc(sizeof(Vertex) * numVerticies);
}

void killModel(Model* model) {
    free(model->verticies);
}

void setVertex(Model* model, int index, Vertex vertex) {
    model->verticies[index] = vertex;
}
