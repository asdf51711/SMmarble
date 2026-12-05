//
//  main.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "smm_object.h"
#include "smm_database.h"
#include "smm_common.h"

#define BOARDFILEPATH "marbleBoardConfig.txt"
#define FOODFILEPATH  "marbleFoodConfig.txt"
#define FESTFILEPATH  "marbleFestivalConfig.txt"

#define SMMNODE_TYPE_LECTURE     0
#define SMMNODE_TYPE_RESTAURANT  1
#define SMMNODE_TYPE_LABORATORY  2
#define SMMNODE_TYPE_HOME        3
#define SMMNODE_TYPE_GOTOLAB     4
#define SMMNODE_TYPE_FOODCHANCE  5
#define SMMNODE_TYPE_FESTIVAL    6

#define MAX_GRADE_CNT            9

// board configuration parameters
static int board_nr;
static int food_nr;
static int festival_nr;
static int player_nr;

typedef struct {
    int credit;
    int energy;
    int position;
    int inLab;
    int labTarget;
    char name[MAX_CHARNAME];
} smm_player_t;

static smm_player_t player[MAX_PLAYER];

static void flushInputLine(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        ;
    }
}

static int findLabIndex(void)
{
    int i;
    for (i = 0; i < board_nr; i++)
    {
        void* node = smmdb_getData(LISTNO_NODE, i);
        if (node != NULL && smmObj_getNodeGradeType(node) == SMMNODE_TYPE_LABORATORY)
        {
            return i;
        }
    }
    return 0;
}

static int isLectureTaken(int curPlayer, const char* lecName)
{
    int len = smmdb_len(LISTNO_OFFSET_GRADE + curPlayer);
    int i;
    for (i = 0; i < len; i++)
    {
        void* obj = smmdb_getData(LISTNO_OFFSET_GRADE + curPlayer, i);
        if (obj != NULL && strcmp(smmObj_getNodeGradeName(obj), lecName) == 0)
        {
            return 1;
        }
    }
    return 0;
}

void generatePlayers(int n, int initEnergy)
{
    int i;

    for (i = 0; i < n; i++)
    {
        printf("%i'th player name : ", i + 1);
        scanf("%199s", player[i].name);
        flushInputLine();
        player[i].credit = 0;
        player[i].energy = initEnergy;
        player[i].position = 0;
        player[i].inLab = 0;
        player[i].labTarget = 0;
    }
}

void printPlayerStatus(void)
{
    int i;
    printf("\n========================== PLAYER STATUS ==========================\n");
    for (i = 0; i < player_nr; i++)
    {
        void* node = smmdb_getData(LISTNO_NODE, player[i].position);
        const char* nodeName = (node != NULL) ? smmObj_getNodeGradeName(node) : "Unknown";
        const char* labState = player[i].inLab ? "EXP" : "NORMAL";
        printf("%s at %i.%s (%s), credit: %i, energy: %i\n",
               player[i].name,
               player[i].position,
               nodeName,
               labState,
               player[i].credit,
               player[i].energy);
    }
    printf("===================================================================\n\n");
}

void printGrades(int targetPlayer)
{
    int len = smmdb_len(LISTNO_OFFSET_GRADE + targetPlayer);
    int i;

    printf("\n[%s's Taken Lectures | Total Credit: %i]\n",
           player[targetPlayer].name,
           player[targetPlayer].credit);
    if (len == 0)
    {
        printf("  (none)\n");
    }
    for (i = 0; i < len; i++)
    {
        void* obj = smmdb_getData(LISTNO_OFFSET_GRADE + targetPlayer, i);
        if (obj != NULL)
        {
            printf("  - %s | credit: %i | grade: %s\n",
                   smmObj_getNodeGradeName(obj),
                   smmObj_getNodeGradeCredit(obj),
                   smmObj_getGradeName(smmObj_getNodeGradeGrade(obj)));
        }
    }
    printf("\n");
}

void goForward(int curPlayer, int step)
{
    int i;
    void* homeNode = smmdb_getData(LISTNO_NODE, 0);
    int homeEnergy = (homeNode != NULL) ? smmObj_getNodeGradeEnergy(homeNode) : 0;

    if (board_nr <= 0)
    {
        return;
    }

    for (i = 0; i < step; i++)
    {
        player[curPlayer].position = (player[curPlayer].position + 1) % board_nr;
        printf("%s->", smmObj_getNodeGradeName(smmdb_getData(LISTNO_NODE, player[curPlayer].position)));

        if (player[curPlayer].position == 0)
        {
            player[curPlayer].energy += homeEnergy;
            printf("\n -> Passed HOME! charged %i energy (current energy: %i)\n",
                   homeEnergy,
                   player[curPlayer].energy);
        }
    }
    printf("\n");
}

int rolldie(int curPlayer)
{
    char c;
    printf(" Press any key to roll a die (press g to see grade): ");
    c = (char)getchar();
    if (c != '\n')
    {
        flushInputLine();
    }

    if (c == 'g')
    {
        printGrades(curPlayer);
    }

    return (rand() % MAX_DIE + 1);
}

// action code when a player stays at a node
void actionNode(int curPlayer)
{
    int pos = player[curPlayer].position;
    void* curNode = smmdb_getData(LISTNO_NODE, pos);
    int type = (curNode != NULL) ? smmObj_getNodeGradeType(curNode) : -1;

    switch (type)
    {
        case SMMNODE_TYPE_LECTURE:
        {
            char* lecName = smmObj_getNodeGradeName(curNode);
            int credit = smmObj_getNodeGradeCredit(curNode);
            int energy = smmObj_getNodeGradeEnergy(curNode);
            char sel[MAX_CHARNAME];

            if (isLectureTaken(curPlayer, lecName))
            {
                printf(" -> %s already took %s.\n", player[curPlayer].name, lecName);
                break;
            }

            if (player[curPlayer].energy < energy)
            {
                printf(" -> Not enough energy for %s (have: %i, need: %i).\n",
                       lecName, player[curPlayer].energy, energy);
                break;
            }

            while (1)
            {
                printf(" -> Lecture %s (credit:%i, energy:%i). join or drop? : ",
                       lecName, credit, energy);
                if (scanf("%199s", sel) != 1)
                {
                    flushInputLine();
                    continue;
                }
                flushInputLine();

                if (strcmp(sel, "join") == 0)
                {
                    int grade = rand() % MAX_GRADE_CNT;
                    void* gradePtr = smmObj_genNodeGradeObj(lecName, type, credit, energy, grade);
                    smmdb_addTail(LISTNO_OFFSET_GRADE + curPlayer, gradePtr);
                    player[curPlayer].credit += credit;
                    player[curPlayer].energy -= energy;
                    printf(" -> Joined %s! grade: %s, credit: %i, energy: %i\n",
                           lecName,
                           smmObj_getGradeName(grade),
                           player[curPlayer].credit,
                           player[curPlayer].energy);
                    break;
                }
                else if (strcmp(sel, "drop") == 0)
                {
                    printf(" -> Dropped %s.\n", lecName);
                    break;
                }
                else
                {
                    printf(" -> Type 'join' or 'drop'.\n");
                }
            }
            break;
        }

        case SMMNODE_TYPE_RESTAURANT:
        {
            int charge = smmObj_getNodeGradeEnergy(curNode);
            player[curPlayer].energy += charge;
            printf(" -> Restaurant %s: charged %i energy (current energy: %i)\n",
                   smmObj_getNodeGradeName(curNode), charge, player[curPlayer].energy);
            break;
        }

        case SMMNODE_TYPE_LABORATORY:
        {
            if (player[curPlayer].inLab)
            {
                int cost = smmObj_getNodeGradeEnergy(curNode);
                int dice = (rand() % MAX_DIE) + 1;
                player[curPlayer].energy -= cost;
                printf(" -> Experiment roll: %i (target >= %i), energy cost: %i (energy: %i)\n",
                       dice, player[curPlayer].labTarget, cost, player[curPlayer].energy);

                if (dice >= player[curPlayer].labTarget)
                {
                    player[curPlayer].inLab = 0;
                    player[curPlayer].labTarget = 0;
                    printf(" -> Experiment success! %s is released from lab.\n", player[curPlayer].name);
                }
                else
                {
                    printf(" -> Experiment failed. %s stays in lab.\n", player[curPlayer].name);
                }
            }
            else
            {
                printf(" -> At %s (not in experiment).\n", smmObj_getNodeGradeName(curNode));
            }
            break;
        }

        case SMMNODE_TYPE_HOME:
        {
            printf(" -> Stayed at HOME (%s). credit: %i, energy: %i\n",
                   smmObj_getNodeGradeName(curNode), player[curPlayer].credit, player[curPlayer].energy);
            break;
        }

        case SMMNODE_TYPE_GOTOLAB:
        {
            int labIdx = findLabIndex();
            void* labNode = smmdb_getData(LISTNO_NODE, labIdx);
            player[curPlayer].position = labIdx;
            player[curPlayer].inLab = 1;
            player[curPlayer].labTarget = (rand() % MAX_DIE) + 1;
            printf(" -> Go to lab! %s moves to %s and starts experiment (target: %i).\n",
                   player[curPlayer].name,
                   (labNode != NULL) ? smmObj_getNodeGradeName(labNode) : "Lab",
                   player[curPlayer].labTarget);
            break;
        }

        case SMMNODE_TYPE_FOODCHANCE:
        {
            int len = smmdb_len(LISTNO_FOODCARD);
            if (len > 0)
            {
                int idx = rand() % len;
                void* card = smmdb_getData(LISTNO_FOODCARD, idx);
                int charge = (card != NULL) ? smmObj_getNodeGradeEnergy(card) : 0;
                player[curPlayer].energy += charge;
                printf(" -> Food chance! picked %s (%+i energy) -> current energy: %i\n",
                       (card != NULL) ? smmObj_getNodeGradeName(card) : "Card",
                       charge,
                       player[curPlayer].energy);
            }
            break;
        }

        case SMMNODE_TYPE_FESTIVAL:
        {
            int len = smmdb_len(LISTNO_FESTCARD);
            if (len > 0)
            {
                int idx = rand() % len;
                void* card = smmdb_getData(LISTNO_FESTCARD, idx);
                printf(" -> Festival mission! %s\n",
                       (card != NULL) ? smmObj_getNodeGradeName(card) : "Mission");
            }
            break;
        }

        default:
            break;
    }
}

int main(int argc, const char * argv[]) {
    FILE* fp;
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    int turn = 0;
    int initEnergy = 0;

    (void)argc;
    (void)argv;

    board_nr = 0;
    food_nr = 0;
    festival_nr = 0;

    srand((unsigned int)time(NULL));

    // 1. import parameters ---------------------------------------------------------------------------------
    // 1-1. boardConfig
    if ((fp = fopen(BOARDFILEPATH, "r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", BOARDFILEPATH);
        getchar();
        return -1;
    }

    printf("Reading board component......\n");
    while (4 == fscanf(fp, "%199s %i %i %i", name, &type, &credit, &energy))
    {
        void* nodePtr = smmObj_genNodeGradeObj(name, type, credit, energy, 0);
        smmdb_addTail(LISTNO_NODE, nodePtr);
        if (board_nr == 0)
        {
            initEnergy = energy;
        }
        board_nr++;
    }
    fclose(fp);
    printf("Total number of board nodes : %i\n", board_nr);

    // 2. food card config
    if ((fp = fopen(FOODFILEPATH, "r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        return -1;
    }

    printf("\n\nReading food card component......\n");
    while (fscanf(fp, "%199s %d", name, &energy) == 2)
    {
        void* foodPtr = smmObj_genNodeGradeObj(name, SMMNODE_TYPE_FOODCHANCE, 0, energy, 0);
        smmdb_addTail(LISTNO_FOODCARD, foodPtr);
        food_nr++;
    }
    fclose(fp);
    printf("Total number of food cards : %i\n", food_nr);

    // 3. festival card config
    if ((fp = fopen(FESTFILEPATH, "r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTFILEPATH);
        return -1;
    }

    printf("\n\nReading festival card component......\n");
    while (fscanf(fp, "%199s", name) == 1)
    {
        void* festPtr = smmObj_genNodeGradeObj(name, SMMNODE_TYPE_FESTIVAL, 0, 0, 0);
        smmdb_addTail(LISTNO_FESTCARD, festPtr);
        festival_nr++;
    }
    fclose(fp);
    printf("Total number of festival cards : %i\n", festival_nr);

    // 2. Player configuration ---------------------------------------------------------------------------------
    do
    {
        printf("Input player no. :");
        if (scanf("%i", &player_nr) != 1)
        {
            flushInputLine();
            player_nr = -1;
            continue;
        }
        flushInputLine();
    } while (player_nr <= 0 || player_nr > MAX_PLAYER);

    generatePlayers(player_nr, initEnergy);

    // 3. SM Marble game starts ---------------------------------------------------------------------------------
    while (1)
    {
        int curPlayer = turn % player_nr;
        int pos;

        // 4-1. initial printing
        printPlayerStatus();

        // 4-2. die rolling (if not in experiment)
        if (player[curPlayer].inLab)
        {
            pos = player[curPlayer].position;
            printf("%s is in experiment at %i.%s\n",
                   player[curPlayer].name,
                   pos,
                   smmObj_getNodeGradeName(smmdb_getData(LISTNO_NODE, pos)));
        }
        else
        {
            int die_result = rolldie(curPlayer);
            goForward(curPlayer, die_result);
            pos = player[curPlayer].position;

            printf("node %i : %s, %i, %i, %i\n",
                   pos,
                   smmObj_getNodeGradeName(smmdb_getData(LISTNO_NODE, pos)),
                   smmObj_getNodeGradeType(smmdb_getData(LISTNO_NODE, pos)),
                   smmObj_getNodeGradeCredit(smmdb_getData(LISTNO_NODE, pos)),
                   smmObj_getNodeGradeEnergy(smmdb_getData(LISTNO_NODE, pos)));
        }

        // 4-4. take action at the destination node of the board
        actionNode(curPlayer);

        // 4-5. graduation check (credit >= GRADUATE_CREDIT and at HOME(0))
        if (player[curPlayer].credit >= GRADUATE_CREDIT && player[curPlayer].position == 0)
        {
            printf("\n%s graduates with %i credits!\n",
                   player[curPlayer].name,
                   player[curPlayer].credit);
            printGrades(curPlayer);
            break;
        }

        // 4-6. next turn
        turn++;
    }

    return 0;
}