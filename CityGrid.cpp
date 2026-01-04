#include "CityGrid.hpp"
#include <iostream>

// limitele orasului
const float CITY_MIN_X = -3850.0f;
const float CITY_MAX_X = 1700.0f;

const float CITY_MIN_Z = -2200.0f;
const float CITY_MAX_Z = 6.0f;

//dimensiunea unei celule 
const float CELL_SIZE = 10.0f;

//dimensiunea gridului
const int GRID_X = 555; // (1700 - -3850) / 10
const int GRID_Z = 221; // (6 - -2200) / 10

// matricea de coliziune
int cityGrid[GRID_X][GRID_Z] = { 0 };

// conversie din coordonatele x/z intr-un index grid
int worldToGridX(float x)
{
    return (int)((x - CITY_MIN_X) / CELL_SIZE);
}
int worldToGridZ(float z)
{
    return (int)((z - CITY_MIN_Z) / CELL_SIZE);
}

// blocharea unei zone
void blockArea(float minX, float maxX, float minZ, float maxZ)
{
    int gxMin = worldToGridX(minX);
    int gxMax = worldToGridX(maxX);
    int gzMin = worldToGridZ(minZ);
    int gzMax = worldToGridZ(maxZ);
    for (int x = gxMin; x <= gxMax; x++)
    {
        for (int z = gzMin; z <= gzMax; z++)
        {
            if (x >= 0 && x < GRID_X && z >= 0 && z < GRID_Z)
            {
                cityGrid[x][z] = 1; // BLOCAT
            }
        }
    }
}

// verifica daca o pozitie e blocata sau nu
bool isBlocked(float worldX, float worldZ)
{
    int gx = worldToGridX(worldX);
    int gz = worldToGridZ(worldZ);
    std::cout << "Grid: " << gx << " " << gz  << " = " << cityGrid[gx][gz] << std::endl;
    if (gx < 0 || gx >= GRID_X || gz < 0 || gz >= GRID_Z)
        return false; // in afara orasului = blocat

    return cityGrid[gx][gz] == 1;
}

void initCityGrid()
{
    // cladirea 1  cu teren de baschet
    blockArea(-1871 ,-1528.5,-988.0, -984.0);
    blockArea(-1871, -1841.5, -1168.5, -996.0);
    blockArea(-1830.5, -1523, -1168.5, -1168.0);
    blockArea(-1523, -1502, -1337.5, -1171.5);
    blockArea(-2081,-1523, -1337.5 ,-1335.5);
    blockArea(-2081, -2079, -1335.5, -1010);
    blockArea(-2250, -2079, -1010, -989.5);
    blockArea(-2252, -2250, -989.5, -796);
    blockArea(-2252 ,-1515, -803, -796);
    blockArea(-1519, -1515,-987, -803);

    //cladirea cu benzinaria
    blockArea(-1339, -1220, -880, -880);
    blockArea(-1220, -1220, -990, -880);
    blockArea(-1220, -1163, -990, -990);
    blockArea(-1189 ,-1163, -1337, -990);
    blockArea(-1331, - 1189, -1337, -1337);
    blockArea(-1334, -1331, -1337, -880);

    //cladirea din spatele benzinariei
    blockArea(-1335, -1335, -2060, -1525);
    blockArea(-1335, -1189, -1525, -1525);
    blockArea(-1189, -1189, -2060, -1525);
    blockArea(-1335, -1189, -2060, -2060);
    
    //city arms
    blockArea(-972, -972, -2060, -1884);
    blockArea(-972, -600, -1884, -1884);
    blockArea(-600, -600, -2060, -1884);
    blockArea(-972, -600, -2060, -2060);


    //cladirea albastra din fata city arms
    blockArea(-984, -625, -1549, -1519);
    blockArea(-625, -625, -1702, -1549);
    blockArea(-980, -625, -1702, -1702);
    blockArea(-984, -980, -1702, -1519);

    //cladirea cu terenul de baschet de langa benzinarie
    blockArea(-990, -990, -1337, -1164);
    blockArea(-990, -798, -1164, -1164);
    blockArea(-798, -798, -1337, -1164);
    blockArea(-990, -798, -1337, -1137);

    //farmacia
    blockArea(286, 286, -985, -810);
    blockArea(286,625,-985, -985);
    blockArea(625,625, -989, -810);
    blockArea(286, 625, -810, -810);


    // cladirea capat albastra
    blockArea(-2422, -2422, -985, -823);
    blockArea(-2785, -2422,-991, -985);
    blockArea(-2785, -2785, -991, -797);
    blockArea(-2785, -2422, -823, -797);

    // cladirea ce mai din capat
    blockArea(-3495, -2966, -975, -975);
    blockArea(-3495, -3495, -975, -818);
    blockArea(-3495, -2966, -818, -818);
    blockArea(-2966, -2966, -975, -818);

    // cladire albastra 
    blockArea(-2061,-1870, -1513, -1513);
    blockArea(-1870, -1870, -1708, -1513);
    blockArea(-2061, -1870, -1708, -1708);
    blockArea(-2061, -2061, -1708, -1513);

    // cladirea cu peste
    blockArea(-82, -80, -1519, -814);
    blockArea(-466, -82, -821, -814);
    blockArea(-609,-466, -841, -821);
    blockArea(-621, -609, -1178, -841);
    blockArea(-621, -441, -1178, -1165);
    blockArea(-441, -441, -1165, -975);
    blockArea(-441, -255, -975, -975);
    blockArea(-255, -255, -1363, -975);
    blockArea(-255, -213, -1525, -1363);
    blockArea(-213, -80, -1525, -1519);

    //masina
    blockArea(-1246, -1241, -843, -818);
    blockArea(-1241, -1184, -843, -831);
    blockArea(-1196, -1184, -831, -804);
    blockArea(-1246, -1196, -818, -804);

    //stalpi luminat
    blockArea(587, 587, -639, -639);
    blockArea(289, 289, -789.8, -789.8);
    blockArea(83.6, 83, -640.8, -640);
    blockArea(84.8, 84.0, -789.35, -789.35);
    blockArea(-62.6, -62.6, -639.2, -639.2);
    blockArea(-62.5, -62.5, -790.8, -790.8);
    blockArea(87, 87, -788.3, -788.3);
    blockArea(-480.3, -480.3, -642.5, -642.5);
    blockArea(-634, -634, -640, -640);
    blockArea(-636, -636, -790, -790);
    blockArea( -787, -787, -639.5, -639.5);
    blockArea(-783, -783, -787, -787);

    blockArea(-1353.5, -1353.5, -461.5, -461.5);
    blockArea(-1355, -1355, -787.5, -787.5);
    blockArea(-1505, -1505, -642, -642);
    blockArea(-1505, -1505, -791, -791);
    blockArea(-1782, -1782, -639, -639);
    blockArea(-1882, -1882, -788, -788);

    blockArea(-2089, -2089, -633.5, -633.5);
    blockArea(-2249.5, -2249.5, -640, -640);
    blockArea(-2256, -2256, -639, -639);
    blockArea(-2408.7, -2408.7, -638, -638);
    blockArea(-2406, -2406, -791.5, -791.5);
    blockArea(-2599, -2599, -640, -640);
    blockArea(-2800, -2800, -638.5, -638.5);
    blockArea(-2791, -2791, -790.5, -790.5);
    blockArea(-2943.3, -3943.3, -636, -636);
    blockArea(-2947, -2947, -787, -787);
    blockArea(-3181, -3181, -640, -640);
    blockArea(-3497.5, -3497.5, -788, -788);
    blockArea(-3695, -3695, -789, -789);
    blockArea(-3840, -3840, -635.7, -635.7);
    blockArea(-3840, -3840, -789.5, -789.5);

    // cosuri de basket
    blockArea(-884, -884, -815, -815);
    blockArea(-1535, -1535, -1083, -1083);
    blockArea(-3585.5, -3585.5, -817.3, -817.3);
    blockArea(-3585, -3585, -1156.5, -1156.5);

}
