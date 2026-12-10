# Game Engine
## What

This is a engine I've made for a planned game. It is low-level and uses D3D12.

## Why
I chosen to abandon the game after realising a lot of work was in the engine itself rather than game and i wasn't enjoying it anumore. I went ahead and gave away the engine and allow it to be used in academia and research, with credit of course.

## Key features

- Unprecedented Multi-region heap system
- IO Ring, never seen before in a game engine.
- Planned to reuse the same swap chain buffers for everything, rather than separate heaps, while navigating D3D12's strict rules on reinterpretation. (I planned to use the enhanced version rather than the simple)


## Testing

This has been tested quite extensively and as far as im aware there are no errors or outstanding issues. This uses C23 and expects Clang.

## Now Go!


Have fun with this. Fork it, whatever.
