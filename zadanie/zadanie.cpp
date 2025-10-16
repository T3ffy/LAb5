// zadanie.cpp: определяет точку входа для консольного приложения.
//

#include "stdafx.h"


#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <Windows.h>

void generateAdjacencyMatrix(int n);
int countEdges(int** adjacencyMatrix, int n);
void findVertices(int** adjacencyMatrix, int n);
void generateIncidenceMatrix(int n, int** adjacencyMatrix);
void findVerticesByIncidenceMatrix(int n, int** incidenceMatrix, int edgeCount);

void generateAdjacencyMatrix(int n) {
    int** adjacencyMatrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        adjacencyMatrix[i] = (int*)malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adjacencyMatrix[i][j] = 0;
        }
    }


    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) { // Петли не учитываем
                int edge = rand() % 2;
                adjacencyMatrix[i][j] = edge;
            }
        }
    }


    printf("Матрица смежности для ориентированного графа:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", adjacencyMatrix[i][j]);
        }
        printf("\n");
    }


    int edgeCount = countEdges(adjacencyMatrix, n);
    printf("Количество рёбер в графе: %d\n", edgeCount);


    findVertices(adjacencyMatrix, n);

    generateIncidenceMatrix(n, adjacencyMatrix);


    for (int i = 0; i < n; i++) {
        free(adjacencyMatrix[i]);
    }
    free(adjacencyMatrix);
}

int countEdges(int** adjacencyMatrix, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            count += adjacencyMatrix[i][j];
        }
    }
    return count;
}

void findVertices(int** adjacencyMatrix, int n) {
    int* isolated = (int*)malloc(n * sizeof(int));
    int* terminal = (int*)malloc(n * sizeof(int));
    int* source = (int*)malloc(n * sizeof(int)); // Источники (степень захода = 0)
    int* sink = (int*)malloc(n * sizeof(int));   // Стоки (степень исхода = 0)
    int isolatedCount = 0, terminalCount = 0, sourceCount = 0, sinkCount = 0;

    for (int i = 0; i < n; i++) {
        int outDegree = 0; // степень исхода
        int inDegree = 0;  // степень захода

        for (int j = 0; j < n; j++) {
            outDegree += adjacencyMatrix[i][j];   // Исходящие рёбра
            inDegree += adjacencyMatrix[j][i];    // Входящие рёбра
        }


        if (outDegree == 0 && inDegree == 0) {
            isolated[isolatedCount++] = i;
        }

        else if (outDegree + inDegree == 1) {
            terminal[terminalCount++] = i;
        }

        if (inDegree == 0 && outDegree > 0) {
            source[sourceCount++] = i;
        }

        if (outDegree == 0 && inDegree > 0) {
            sink[sinkCount++] = i;
        }
    }


    printf("Изолированные вершины: ");
    for (int i = 0; i < isolatedCount; i++) {
        printf("%d ", isolated[i] + 1);
    }
    printf("\n");

    printf("Концевые вершины: ");
    for (int i = 0; i < terminalCount; i++) {
        printf("%d ", terminal[i] + 1);
    }
    printf("\n");

    printf("Источники (вершины без входящих рёбер): ");
    for (int i = 0; i < sourceCount; i++) {
        printf("%d ", source[i] + 1);
    }
    printf("\n");

    printf("Стоки (вершины без исходящих рёбер): ");
    for (int i = 0; i < sinkCount; i++) {
        printf("%d ", sink[i] + 1);
    }
    printf("\n");


    free(isolated);
    free(terminal);
    free(source);
    free(sink);
}

void findVerticesByIncidenceMatrix(int n, int** incidenceMatrix, int edgeCount) {
    int* isolated = (int*)malloc(n * sizeof(int));
    int* terminal = (int*)malloc(n * sizeof(int));
    int* source = (int*)malloc(n * sizeof(int));
    int* sink = (int*)malloc(n * sizeof(int));
    int isolatedCount = 0, terminalCount = 0, sourceCount = 0, sinkCount = 0;

    for (int i = 0; i < n; i++) {
        int outDegree = 0;
        int inDegree = 0;

        for (int j = 0; j < edgeCount; j++) {
            if (incidenceMatrix[i][j] == 1) outDegree++;      // Исходящее ребро
            else if (incidenceMatrix[i][j] == -1) inDegree++; // Входящее ребро
        }

        if (outDegree == 0 && inDegree == 0) {
            isolated[isolatedCount++] = i;
        }
        else if (outDegree + inDegree == 1) {
            terminal[terminalCount++] = i;
        }
        if (inDegree == 0 && outDegree > 0) {
            source[sourceCount++] = i;
        }
        if (outDegree == 0 && inDegree > 0) {
            sink[sinkCount++] = i;
        }
    }


    printf("Изолированные вершины: ");
    for (int i = 0; i < isolatedCount; i++) {
        printf("%d ", isolated[i] + 1);
    }
    printf("\n");

    printf("Концевые вершины: ");
    for (int i = 0; i < terminalCount; i++) {
        printf("%d ", terminal[i] + 1);
    }
    printf("\n");

    printf("Источники (вершины без входящих рёбер): ");
    for (int i = 0; i < sourceCount; i++) {
        printf("%d ", source[i] + 1);
    }
    printf("\n");

    printf("Стоки (вершины без исходящих рёбер): ");
    for (int i = 0; i < sinkCount; i++) {
        printf("%d ", sink[i] + 1);
    }
    printf("\n");


    free(isolated);
    free(terminal);
    free(source);
    free(sink);
}

void generateIncidenceMatrix(int n, int** adjacencyMatrix) {
    int edgeCount = countEdges(adjacencyMatrix, n);

    int** incidenceMatrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        incidenceMatrix[i] = (int*)malloc(edgeCount * sizeof(int));
        for (int j = 0; j < edgeCount; j++) {
            incidenceMatrix[i][j] = 0; 
        }
    }

    int edgeIndex = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (adjacencyMatrix[i][j] == 1) {
                incidenceMatrix[i][edgeIndex] = 1;   // Начало ребра
                incidenceMatrix[j][edgeIndex] = -1;  // Конец ребра
                edgeIndex++;
            }
        }
    }

    printf("Матрица инцидентности:\n");
    for (int i = 0; i < n; i++) { 
        for (int j = 0; j < edgeCount; j++) {

            printf("%2d ", incidenceMatrix[i][j]);
        }
        printf("\n");
    }
    printf("\nРазмер графа определяется количеством столбцов в матрице инцидентности.\nРазмер графа: %d\n", edgeCount);
    findVerticesByIncidenceMatrix(n, incidenceMatrix, edgeCount);
    for (int i = 0; i < n; i++) {
        free(incidenceMatrix[i]);
    }
    free(incidenceMatrix);
}
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned int)time(0)); 
    int n;
    printf("Введите количество вершин графа: ");
    scanf("%d", &n);
    generateAdjacencyMatrix(n);
	system("pause");
	return 0;
}