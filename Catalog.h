#include "games/Run.h"
#include "games/Rally.h"
#include "games/Hopper.h"
#include "games/Serpent.h"
#include "games/Defense.h"
static const Title *titles[]={&run,&rally,&hopper,&serpent,&defense};
enum {Count=sizeof titles/sizeof *titles};
