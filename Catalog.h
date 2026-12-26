#include "games/Run.h"
#include "games/Rally.h"
#include "games/Hopper.h"
static const Title *titles[]={&run,&rally,&hopper};
enum {Count=sizeof titles/sizeof *titles};
