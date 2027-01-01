#include "games/Blast.h"
#include "games/Dash.h"
#include "games/Defense.h"
#include "games/Hopper.h"
#include "games/Quest.h"
#include "games/Rally.h"
#include "games/Run.h"
#include "games/Rush.h"
#include "games/Mayhem.h"
#include "games/Serpent.h"
static const Title *titles[] = {&run,   &rally, &hopper, &serpent, &defense,
                                &blast, &rush,  &mayhem, &dash,    &quest};
enum { Count = sizeof titles / sizeof *titles };
