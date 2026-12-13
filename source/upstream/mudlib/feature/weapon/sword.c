

varargs void init_damage(int, int, int, int, mixed...);

void
setup_sword(int x, int y, int z, int r)
{
    if( x < 1 || x > 5 )
        error("damage multiplier out of range.\n");
    if( y < 1 || y > 20 )
        error("damage range out of range.\n");
    if( z < 1 || z > 150 )
        error("damage strength bonus out of range.\n");
    if( r < -x || r > 10 )
        error("damage roll out of range.\n");

    // 同一件武器拿主手或副手素質相同，兩手共用同一組（使用者指示，2026-12-13）。
    init_damage(x, y, z, r, "sword", "secondhand sword");
    init_damage(x, y*3/2, z*4/3, r, "twohanded sword");
}

