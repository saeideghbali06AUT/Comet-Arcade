#include "games/Run.h"
#include "games/Rally.h"
#include "games/Hopper.h"
#include "games/Serpent.h"
#include "games/Defense.h"
#include "games/Blast.h"
#include "games/Rush.h"
#include "games/Mayhem.h"
#include "games/Dash.h"
#include "games/Quest.h"
static const Title *titles[]={&run,&rally,&hopper,&serpent,&defense,&blast,&rush,&mayhem,&dash,&quest};
enum {Count=sizeof titles/sizeof *titles};
