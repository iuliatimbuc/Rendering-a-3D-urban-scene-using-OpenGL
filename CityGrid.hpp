#pragma once

// limitele orasului 
extern const float CITY_MIN_X;
extern const float CITY_MAX_X;

extern const float CITY_MIN_Z;
extern const float CITY_MAX_Z;

// dimensiunea unei celule
extern const float CELL_SIZE;

// dimensiunea gridului
extern const int GRID_X;
extern const int GRID_Z;

// gridul de coliziune
extern int cityGrid[555][221];

int worldToGridX(float x);
int worldToGridZ(float z);
bool isBlocked(float worldX, float worldZ);
void initCityGrid();