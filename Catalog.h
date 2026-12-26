#include "games/Run.h"
#include "games/Rally.h"
#include "games/Hopper.h"
#include "games/Serpent.h"
#include "games/Defense.h"
#include "games/Blast.h"
#include "games/Rush.h"
static const Title *titles[]={&run,&rally,&hopper,&serpent,&defense,&blast,&rush};
enum {Count=sizeof titles/sizeof *titles};
