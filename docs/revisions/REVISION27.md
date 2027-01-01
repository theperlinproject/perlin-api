# Perlin API revision 27

[Wire contract](../../api/graphics/77_culling.papi) · [Revision 26](REVISION26.md)

Revision 27 lets a plugin decide what the client leaves out of the picture. It only adds.

## Culling

The game already leaves out what lies outside the view. These calls let a plugin go further, for example with entity culling behind walls.

1. `CullActorsGet`, `CullBlockEntitiesGet` and `CullSectionsGet` list what is loaded, with bounds and whether the last frame drew it.
2. `CullBoxesTest` checks up to 4,096 boxes at once against the frustum, against opaque blocks, or both. `CullViewGet` returns the planes for tests of your own.
3. `CullActorsSet`, `CullBlockEntitiesSet` and `CullSectionsSet` leave things out of the picture. Nothing else changes: hidden actors keep moving and can be hit.
4. `CullStatsGet` shows the effect.

Use a short lease in `ticks`, so everything returns if the plugin stalls. Test slightly enlarged boxes to avoid pop-in when the camera moves.

`ticks` is a lease; 0 keeps the list until it is replaced or cleared.

Two plugins to start from: [entity-culling](../../examples/entity-culling) leaves out actors and block entities behind walls, [frustum-culling](../../examples/frustum-culling) works out the view itself.
