#pragma once

#include "types.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_020717b0.h"

struct AddIngredientsEntry;
struct AddIngredientsRecipe;

extern struct AddIngredientsEntry *gAddIngredientsTables[];
extern struct AddIngredientsRecipe gAddIngredientsRecipes[];
extern u8 gAddIngredientsSpNcbrFormat[];
extern u8 gAddIngredientsSpNcerFormat[];
extern u8 gAddIngredientsSpNanrFormat[];
extern u8 gAddIngredientsSpNclrFormat[];
extern u8 gAddIngredientsUpNcgrFormat[];
extern u8 gAddIngredientsUpNcerFormat[];
extern u8 gAddIngredientsUpNclrFormat[];

void AddIngredientsLoad(void);
s32 AddIngredientsLoadScreen(void);
void AddIngredientsExit(void);
void AddIngredientsUpdate(void);
void AddIngredientsInit(void);
void EndSleep(void);
