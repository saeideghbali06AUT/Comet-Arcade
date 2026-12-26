#include "games/Run.h"
#include "games/Rally.h"
#include "games/Hopper.h"
#include "games/Serpent.h"
#include "games/Defense.h"
#include "games/Blast.h"
static const Title *titles[]={&run,&rally,&hopper,&serpent,&defense,&blast};
enum {Count=sizeof titles/sizeof *titles};
