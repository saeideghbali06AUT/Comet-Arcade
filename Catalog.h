#include "games/Run.h"
#include "games/Rally.h"
#include "games/Hopper.h"
#include "games/Serpent.h"
static const Title *titles[]={&run,&rally,&hopper,&serpent};
enum {Count=sizeof titles/sizeof *titles};
