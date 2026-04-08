#include <mpi.h>
#include <iostream>
#include <string.h>

typedef struct {
    float list[15];
    int size;
    char letter;
    double number;
    int x;
    int y;
} ExampleStruct1;

typedef struct {
    int playerlist[30];
    int playerlistSize;
    char levelName[50];
    int levelNameSize;
    long double randVar;
    int gameBoardWidth;
    int gameBoardHeight;
} ExampleStruct2;

typedef struct {
    char playerName[100];
    int playerNameSize;
    float playerHealth;
    float playerMana;
    char itemList[50];
    int itemListSize;
    double warewolfPercentage;
} ExampleStruct3;

MPI_Datatype createStruct1Type() {
    ExampleStruct1 s;
    int counts[6] = {15, 1, 1, 1, 1, 1};
    MPI_Datatype types[6] = {MPI_FLOAT, MPI_INT, MPI_CHAR, MPI_DOUBLE, MPI_INT, MPI_INT};
    MPI_Aint offsets[6];
    MPI_Aint base;
    MPI_Get_address(&s, &base);
    MPI_Get_address(&s.list,   &offsets[0]);
    MPI_Get_address(&s.size,   &offsets[1]);
    MPI_Get_address(&s.letter, &offsets[2]);
    MPI_Get_address(&s.number, &offsets[3]);
    MPI_Get_address(&s.x,      &offsets[4]);
    MPI_Get_address(&s.y,      &offsets[5]);
    for (int i = 0; i < 6; i++) offsets[i] -= base;
    MPI_Datatype newType;
    MPI_Type_create_struct(6, counts, offsets, types, &newType);
    MPI_Type_commit(&newType);
    return newType;
}

MPI_Datatype createStruct2Type() {
    ExampleStruct2 s;
    int counts[7] = {30, 1, 50, 1, 1, 1, 1};
    MPI_Datatype types[7] = {MPI_INT, MPI_INT, MPI_CHAR, MPI_INT, MPI_LONG_DOUBLE, MPI_INT, MPI_INT};
    MPI_Aint offsets[7];
    MPI_Aint base;
    MPI_Get_address(&s, &base);
    MPI_Get_address(&s.playerlist,      &offsets[0]);
    MPI_Get_address(&s.playerlistSize,  &offsets[1]);
    MPI_Get_address(&s.levelName,       &offsets[2]);
    MPI_Get_address(&s.levelNameSize,   &offsets[3]);
    MPI_Get_address(&s.randVar,         &offsets[4]);
    MPI_Get_address(&s.gameBoardWidth,  &offsets[5]);
    MPI_Get_address(&s.gameBoardHeight, &offsets[6]);
    for (int i = 0; i < 7; i++) offsets[i] -= base;
    MPI_Datatype newType;
    MPI_Type_create_struct(7, counts, offsets, types, &newType);
    MPI_Type_commit(&newType);
    return newType;
}

MPI_Datatype createStruct3Type() {
    ExampleStruct3 s;
    int counts[7] = {100, 1, 1, 1, 50, 1, 1};
    MPI_Datatype types[7] = {MPI_CHAR, MPI_INT, MPI_FLOAT, MPI_FLOAT, MPI_CHAR, MPI_INT, MPI_DOUBLE};
    MPI_Aint offsets[7];
    MPI_Aint base;
    MPI_Get_address(&s, &base);
    MPI_Get_address(&s.playerName,         &offsets[0]);
    MPI_Get_address(&s.playerNameSize,     &offsets[1]);
    MPI_Get_address(&s.playerHealth,       &offsets[2]);
    MPI_Get_address(&s.playerMana,         &offsets[3]);
    MPI_Get_address(&s.itemList,           &offsets[4]);
    MPI_Get_address(&s.itemListSize,       &offsets[5]);
    MPI_Get_address(&s.warewolfPercentage, &offsets[6]);
    for (int i = 0; i < 7; i++) offsets[i] -= base;
    MPI_Datatype newType;
    MPI_Type_create_struct(7, counts, offsets, types, &newType);
    MPI_Type_commit(&newType);
    return newType;
}

void printStruct1(const ExampleStruct1& s) {
    std::cout << "--- Struct 1 ---" << std::endl;
    std::cout << "List: ";
    for (int i = 0; i < 15; i++) std::cout << s.list[i] << " ";
    std::cout << std::endl;
    std::cout << "Size: " << s.size << std::endl;
    std::cout << "Letter: " << s.letter << std::endl;
    std::cout << "Number: " << s.number << std::endl;
    std::cout << "X: " << s.x << std::endl;
    std::cout << "Y: " << s.y << std::endl;
}

void printStruct2(const ExampleStruct2& s) {
    std::cout << "--- Struct 2 ---" << std::endl;
    std::cout << "Player List: ";
    for (int i = 0; i < 30; i++) std::cout << s.playerlist[i] << " ";
    std::cout << std::endl;
    std::cout << "Player List Size: " << s.playerlistSize << std::endl;
    std::cout << "Level Name: " << s.levelName << std::endl;
    std::cout << "Level Name Size: " << s.levelNameSize << std::endl;
    std::cout << "Rand Var: " << s.randVar << std::endl;
    std::cout << "Board Width: " << s.gameBoardWidth << std::endl;
    std::cout << "Board Height: " << s.gameBoardHeight << std::endl;
}

void printStruct3(const ExampleStruct3& s) {
    std::cout << "--- Struct 3 ---" << std::endl;
    std::cout << "Player Name: " << s.playerName << std::endl;
    std::cout << "Player Name Size: " << s.playerNameSize << std::endl;
    std::cout << "Health: " << s.playerHealth << std::endl;
    std::cout << "Mana: " << s.playerMana << std::endl;
    std::cout << "Item List: " << s.itemList << std::endl;
    std::cout << "Item List Size: " << s.itemListSize << std::endl;
    std::cout << "Werewolf Percentage: " << s.warewolfPercentage << std::endl;
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    MPI_Datatype type1 = createStruct1Type();
    MPI_Datatype type2 = createStruct2Type();
    MPI_Datatype type3 = createStruct3Type();

    ExampleStruct1 s1;
    ExampleStruct2 s2;
    ExampleStruct3 s3;

    if (rank == 0) {
        // --- Fill Struct 1 ---
        for (int i = 0; i < 15; i++) s1.list[i] = i * 1.5f;
        s1.size = 15;
        s1.letter = 'A';
        s1.number = 3.14;
        s1.x = 10;
        s1.y = 20;

        // --- Fill Struct 2 ---
        for (int i = 0; i < 30; i++) s2.playerlist[i] = i;
        s2.playerlistSize = 30;
        strncpy(s2.levelName, "DungeonLevel1", 50);
        s2.levelNameSize = 13;
        s2.randVar = 9.99L;
        s2.gameBoardWidth = 100;
        s2.gameBoardHeight = 50;

        // --- Fill Struct 3 ---
        strncpy(s3.playerName, "HeroPlayer", 100);
        s3.playerNameSize = 10;
        s3.playerHealth = 100.0f;
        s3.playerMana = 75.5f;
        strncpy(s3.itemList, "Sword,Shield", 50);
        s3.itemListSize = 12;
        s3.warewolfPercentage = 0.42;

        // Save copies AFTER filling, BEFORE sending
        ExampleStruct1 original1 = s1;
        ExampleStruct2 original2 = s2;
        ExampleStruct3 original3 = s3;

        // Send to Node 1
        MPI_Send(&s1, 1, type1, 1, 0, MPI_COMM_WORLD);
        MPI_Send(&s2, 1, type2, 1, 1, MPI_COMM_WORLD);
        MPI_Send(&s3, 1, type3, 1, 2, MPI_COMM_WORLD);

        // Wait to receive modified versions back from Node 1
        MPI_Recv(&s1, 1, type1, 1, 3, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&s2, 1, type2, 1, 4, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&s3, 1, type3, 1, 5, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        // Print original versions
        std::cout << "=== Node 0: What I Originally Sent ===" << std::endl;
        printStruct1(original1);
        std::cout << std::endl;
        printStruct2(original2);
        std::cout << std::endl;
        printStruct3(original3);
        std::cout << std::endl;

        // Print what came back
        std::cout << "=== Node 0: What I Received Back ===" << std::endl;
        printStruct1(s1);
        std::cout << std::endl;
        printStruct2(s2);
        std::cout << std::endl;
        printStruct3(s3);

    } else if (rank == 1) {
        // Receive from Node 0
        MPI_Recv(&s1, 1, type1, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&s2, 1, type2, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&s3, 1, type3, 0, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        // Print what was received
        std::cout << "=== Node 1: Received ===" << std::endl;
        printStruct1(s1);
        std::cout << std::endl;
        printStruct2(s2);
        std::cout << std::endl;
        printStruct3(s3);
        std::cout << std::endl;

        // Replace ALL fields with completely new data
        for (int i = 0; i < 15; i++) s1.list[i] = i * 3.0f;
        s1.size = 99;
        s1.letter = 'Z';
        s1.number = 7.77;
        s1.x = 55;
        s1.y = 66;

        for (int i = 0; i < 30; i++) s2.playerlist[i] = i * 2;
        s2.playerlistSize = 15;
        strncpy(s2.levelName, "BossArena99", 50);
        s2.levelNameSize = 11;
        s2.randVar = 1.23L;
        s2.gameBoardWidth = 200;
        s2.gameBoardHeight = 150;

        strncpy(s3.playerName, "DarkKnight", 100);
        s3.playerNameSize = 10;
        s3.playerHealth = 50.0f;
        s3.playerMana = 30.0f;
        strncpy(s3.itemList, "Axe,Potion", 50);
        s3.itemListSize = 10;
        s3.warewolfPercentage = 0.99;

        // Send modified versions back to Node 0
        MPI_Send(&s1, 1, type1, 0, 3, MPI_COMM_WORLD);
        MPI_Send(&s2, 1, type2, 0, 4, MPI_COMM_WORLD);
        MPI_Send(&s3, 1, type3, 0, 5, MPI_COMM_WORLD);
    }

    MPI_Type_free(&type1);
    MPI_Type_free(&type2);
    MPI_Type_free(&type3);
    MPI_Finalize();
    return 0;
}