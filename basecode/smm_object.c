//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <stdlib.h>
#include <string.h>

#define MAX_NODETYPE    7
#define MAX_GRADE       9

#define MAX_NODE        50

#define SMMNODE_TYPE_LECTURE     0
#define SMMNODE_TYPE_RESTAURANT  1
#define SMMNODE_TYPE_LABORATORY  2
#define SMMNODE_TYPE_HOME        3
#define SMMNODE_TYPE_GOTOLAB     4
#define SMMNODE_TYPE_FOODCHANCE  5
#define SMMNODE_TYPE_FESTIVAL    6

#define SMMNODE_GRADE_APLUS      0
#define SMMNODE_GRADE_AZERO      1
#define SMMNODE_GRADE_AMINU      2
#define SMMNODE_GRADE_BPLUS      3
#define SMMNODE_GRADE_BZERO      4
#define SMMNODE_GRADE_BMINU      5
#define SMMNODE_GRADE_CPLUS      6
#define SMMNODE_GRADE_CZERO      7
#define SMMNODE_GRADE_CMINU      8

static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "Lecture",
    "Restaurant",
    "Laboratory",
    "Home",
    "GoToLab",
    "FoodChance",
    "Festival"
};

static char smmGradeName[MAX_GRADE][MAX_CHARNAME] = {
    "A+",
    "A0",
    "A-",
    "B+",
    "B0",
    "B-",
    "C+",
    "C0",
    "C-"
};

typedef struct {
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    int grade;
} smmObj_nodeGrade_t;

// object generation
void* smmObj_genNodeGradeObj(char* name, int type, int credit, int energy, int grade)
{
    smmObj_nodeGrade_t* ptr = (smmObj_nodeGrade_t*)malloc(sizeof(smmObj_nodeGrade_t));
    if (ptr == NULL) {
        return NULL;
    }

    if (name != NULL) {
        strncpy(ptr->name, name, MAX_CHARNAME - 1);
        ptr->name[MAX_CHARNAME - 1] = '\0';
    } else {
        ptr->name[0] = '\0';
    }

    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return (void*)ptr;
}

// member retrieving
char* smmObj_getNodeGradeName(void* ptr)
{
    if (ptr == NULL) {
        return NULL;
    }
    return ((smmObj_nodeGrade_t*)ptr)->name;
}

int smmObj_getNodeGradeType(void* ptr)
{
    if (ptr == NULL) {
        return -1;
    }
    return ((smmObj_nodeGrade_t*)ptr)->type;
}

int smmObj_getNodeGradeCredit(void* ptr)
{
    if (ptr == NULL) {
        return 0;
    }
    return ((smmObj_nodeGrade_t*)ptr)->credit;
}

int smmObj_getNodeGradeEnergy(void* ptr)
{
    if (ptr == NULL) {
        return 0;
    }
    return ((smmObj_nodeGrade_t*)ptr)->energy;
}

int smmObj_getNodeGradeGrade(void* ptr)
{
    if (ptr == NULL) {
        return -1;
    }
    return ((smmObj_nodeGrade_t*)ptr)->grade;
}

// element to string
char* smmObj_getNodeName(int type)
{
    if (type < 0 || type >= MAX_NODETYPE) {
        return "Unknown";
    }
    return smmNodeName[type];
}

char* smmObj_getGradeName(int grade)
{
    if (grade < 0 || grade >= MAX_GRADE) {
        return "Unknown";
    }
    return smmGradeName[grade];
}