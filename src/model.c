#include "model.h"
#include "vertex.h"
#include <stdlib.h>
#include <stdio.h>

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

void addVertex(Model* model, Vertex vertex) {
    Vertex* temp = realloc(model->verticies, (model->numVerticies + 1) * sizeof(Vertex));

    if (temp == NULL) {
        perror("failed to allocate memory for new vertex");
        exit(1);
    }

    model->verticies = temp;
    model->verticies[model->numVerticies] = vertex;
    model->numVerticies++;
}

