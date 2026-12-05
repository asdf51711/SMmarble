//
//  smm_object.h
//  SMMarble object
//
//  Created by Juyeop Kim on 2023/11/05.
//

#ifndef smm_object_h
#define smm_object_h

/* node type :
    lecture,
    restaurant,
    laboratory,
    home,
    experiment,
    foodChance,
    festival
*/

/* grade :
    A+,
    A0,
    A-,
    B+,
    B0,
    B-,
    C+,
    C0,
    C-
*/

// object generation
void* smmObj_genNodeGradeObj(char* name, int type, int credit, int energy, int grade);

// member retrieving
char* smmObj_getNodeGradeName(void* ptr);
int smmObj_getNodeGradeType(void* ptr);
int smmObj_getNodeGradeCredit(void* ptr);
int smmObj_getNodeGradeEnergy(void* ptr);
int smmObj_getNodeGradeGrade(void* ptr);

// element to string
char* smmObj_getNodeName(int type);
char* smmObj_getGradeName(int grade);

#endif