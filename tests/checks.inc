#include <initializer_list>
unsigned kind, state, skill, filter, layer, mode;
unsigned category = 2, discovered = 1, destination = 42, menuGroup = 7;
unsigned cursorChecks, listAdds;
bool mixedLandmarks;
unsigned exhausted[2], reads, writes;
unsigned areaGroup, areaIcons, areaBinds, playerIcons, active = 1;
float pointXYZ[] = {20, 5, 30}, playerXYZ[] = {20, 5, 30};
// Reuse one pane. The native transform must survive every frame change.
alignas(16) float pane[48] = {};
unsigned frames = 18, frame;
uint64_t handle[] = {0, (uint64_t)pane};
float *rgb = pane + 0x60 / 4, *sizeXY = pane + 0x30 / 4;
void guest_trap(const char *why, uint64_t pc) {
  fprintf(stderr, "guest trap %s at %llx\n", why, (unsigned long long)pc);
  exit(1);
}
#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      printf("failed %s line %d type=%u state=%u skill=%u filter=%u layer=%u " \
             "mode=%u\n",                                                      \
             #expr, __LINE__, kind, state, skill, filter, layer, mode);        \
      exit(1);                                                                 \
    }                                                                          \
  } while (0)
void checkStyle(unsigned tint, unsigned shape) {
  if (tint == 8) {
    CHECK(shape == 1 && frame == 1);
    tint = 1;
  }
  const float styles[][3] = {
      {1, 1, 1}, {.78f, 1, 0}, {.34375f, .34375f, .34375f},
      {1, .625f, .125f}, {1, .125f, .125f}, {1, .125f, 1}};
  CHECK(tint < 6);
  if (tint >= 3 && frames >= 18) {
    CHECK(frame == (shape == 10 ? 15 : 12) + tint - 3);
    tint = 0;
  } else {
    CHECK(frame == shape);
  }
  for (int i = 0; i < 3; ++i)
    CHECK(rgb[i] == styles[tint][i]);
  CHECK(sizeXY[0] == .5f && sizeXY[1] == .5f);
}
void call_indirect(Ctx *c, uint64_t t) {
  CHECK(t == 99);
  c->x[0] = kind;
}
void mock(Ctx *c, unsigned f) {
  auto x = c->x;
  switch (f) {
  case 0x776e90:
    cursorChecks++;
    x[0] = 0;
    return;
  case 0x776f00:
    listAdds++;
    return;
  case 0x74d990:
    x[0] = 1;
    return;
  case 0x74d980:
    x[0] = 361;
    return;
  case 0x66c3d0:
    CHECK(rd32(x[1] + 8) == 16);
    wr32(x[0], 1);
    return;
  case 0x66c4e0:
    memcpy((void *)x[1], pointXYZ, sizeof pointXYZ);
    return;
  case 0x78a690:
    CHECK(rd64(x[0] + 8) == (uint64_t)pane);
    x[0] = frames;
    return;
  case 0x78a5d0:
    CHECK(rd64(x[0] + 8) == (uint64_t)pane);
    CHECK(x[1] < frames || x[1] == 77);
    frame = x[1];
    return;
  case 0x2c61c0:
    x[0] = active;
    return;
  case 0x2c64f0:
    x[0] = (uint64_t)pointXYZ;
    return;
  case 0x307c80:
    x[0] = (uint64_t)playerXYZ;
    return;
  case 0x53be30:
    if (x[2] == 9)
      playerIcons++;
    else {
      areaIcons++;
      areaGroup = x[2];
      frame = rd32((uint64_t)icons + 0x7d0 + 4 * areaGroup);
      if (mixedLandmarks) {
        CHECK(areaGroup == 0);
        wr64(x[1] + 0x400, areaIcons);
      }
    }
    CHECK(rd16(x[3]) == 120 && rd16(x[3] + 2) == 240);
    x[0] = mixedLandmarks ? 491 + areaIcons : 492;
    return;
  case 0x7891c0:
    CHECK(x[1] == (mixedLandmarks ? 491 + areaIcons : 492));
    areaBinds++;
    wr64(x[0] + 8, (uint64_t)pane);
    return;
  case 0x3074c0:
    x[0] = 123;
    return;
  case 0x39c600:
    CHECK(x[0] == 0);
    x[0] = 555;
    return;
  case 0x2a5670:
    CHECK(kind == 28 && x[0] == 1 && x[1] >= 0x715c + 42 &&
          x[1] <= 0x715c + 43);
    exhausted[x[1] - 0x715c - 42] = x[2];
    writes++;
    return;
  case 0x2a5a10:
    if (x[0] == 2) {
      CHECK(kind == 9 && x[1] == 0x7c15 + 42);
      x[0] = state;
    } else if (x[1] == 0x715c + 42 || x[1] == 0x715c + 43) {
      CHECK(kind == 28 && x[0] == 1);
      x[0] = exhausted[x[1] - 0x715c - 42];
      reads++;
    } else if (x[1] == 0xc7d9 + 42)
      x[0] = discovered;
    else if (x[1] == 0x9a32 + 48)
      x[0] = filter;
    else
      x[0] = 1;
    return;
  case 0x53bb30:
    x[0] = skill ? 135 : 0;
    return;
  case 0x298340:
    x[0] = (skill != 1);
    return;
  case 0x298380:
    x[0] = (skill == 2);
    return;
  case 0x52a880:
    x[0] = mode;
    return;
  case 0x74cca0:
    x[0] = layer != 0;
    return;
  case 0x74ce20:
    if (kind == 21 || kind == 44) {
      switch (x[1]) {
      case 0x7100c1b6e3ULL: x[0] = category; return;
      case 0x7100c1a59dULL: x[0] = mixedLandmarks ? x[2] : destination; return;
      case 0x7100c1a687ULL: x[0] = 17; return;
      case 0x7100c08047ULL: x[0] = menuGroup; return;
      case 0x7100c1ea53ULL: break;
      default: x[0] = 0; return;
      }
    }
    x[0] = layer == 1 ? 0 : layer;
    return;
  case 0x74e1a0:
    x[0] = mode ? 222 : 0;
    return;
  case 0x600ec0:
    wr64(x[0] + 8, 1);
    return;
  case 0x602570:
    x[0] = 5;
    return;
  case 0xbee370:
    x[0] = 1;
    return;
  case 0xbee380:
    *(uint8_t *)x[0] = 1;
    return;
  default:
    x[0] = 0;
    return;
  }
}
int main() {
  setbuf(stdout, nullptr);
  sizeXY[0] = sizeXY[1] = .5f;
  Ctx ctx = {};
  Ctx *c = &ctx;
  auto x = c->x;
  alignas(16) unsigned char stack[4096] = {}, manager[0x11000] = {},
                            record[96] = {}, object[128] = {}, vtbl[64] = {},
                            entry[48] = {}, map[256] = {};
  x[31] = (uint64_t)stack + 2048;
  wr64((uint64_t)object, (uint64_t)vtbl);
  wr64((uint64_t)vtbl + 16, 99);
  wr32((uint64_t)object + 56, 42);
  wr64((uint64_t)mapPage + 0x9a0, (uint64_t)map);
  wr64((uint64_t)map + 48, (uint64_t)record);
  wr64((uint64_t)map + 56, (uint64_t)record + 24);
  wr32((uint64_t)record + 20, 2);
  wr64((uint64_t)globals + 0x418, (uint64_t)&manager[0]);
  wr64((uint64_t)manager, (uint64_t)manager);
  for (int owner = 0; owner < 2; owner++)
    for (kind = 0; kind < 65; kind++)
      for (int required = 0; required < 2; required++) {
        x[19] = (uint64_t)manager + (owner ? 0xf4b0 : 512);
        x[21] = kind;
        x[8] = required;
        wr64(x[19] + 0x448, (uint64_t)entry);
        wr64(x[19] + 0x450, (uint64_t)entry + 40);
        memset(entry, 0xff, sizeof entry);
        gate(c);
        CHECK(rd32(x[31] + 28) == (owner && kind == 9 ? 0 : required));
        CHECK(x[23] == (uint64_t)entry + 40 && rd64(x[19] + 0x448) == x[23]);
        CHECK(!rd64(x[23] - 40) && !rd64(x[23] - 32) && !rd64(x[23] - 24) &&
              rd64(x[23] - 16) == 555 && rd32(x[23] - 8) == kind &&
              rd64(x[23]) == ~0ULL);
      }
  for (int group = 5; group < 15; group++) {
    x[20] = group;
    CHECK(visible(c) == (group == 7 || group == 9));
  }
  puts("260 owner/type/FSID cases and 10 disabled filters passed");
  auto run = [&](auto fn) {
    uint32_t group = 0, icon = 0;
    x[0] = (uint64_t)object;
    x[1] = (uint64_t)&group;
    x[2] = (uint64_t)&icon;
    for (int i = 19; i < 30; i++)
      x[i] = i + 100;
    fn(c);
    for (int i = 19; i < 30; i++)
      CHECK(x[i] == i + 100);
    CHECK(x[31] == (uint64_t)stack + 2048);
    return x[0] ? int(group + icon * 100) : -1;
  };
  int n = 0;
  for (kind = 0; kind < 65; kind++)
    for (mode = 0; mode < 2; mode++)
      for (state = 0; state < 3; state++)
        for (filter = 0; filter < 2; filter++)
          for (skill = 0; skill < 4; skill++)
            for (layer = 0; layer < 4; layer++) {
              int r = run(f_71003df160);
              if (kind == 9)
                CHECK(r == (state == 1 || layer == 3 ? -1
                            : filter && skill == 3   ? 13
                                                     : 7));
              else
                CHECK(r == run(old_71003df160));
              if (kind == 28 || kind == 31)
                CHECK(r == (layer == 3 ? -1 : kind == 28 ? 7 : 9));
              x[0] = (uint64_t)object;
              f_710053bdc0(c);
              auto tint = x[0] & 3;
              x[0] = (uint64_t)object;
              old_710053bdc0(c);
              CHECK(tint == (kind == 9 ? 3 : (x[0] & 1)));
              x[0] = tint;
              x[1] = (uint64_t)handle;
              x[2] = 7;
              frame = 4;
              f_710053bf64(c);
              checkStyle(tint, 4);
              if (kind != 9) {
                x[0] = tint;
                old_710053bf60(c);
                for (int i = 0; i < 3; ++i)
                  CHECK(rgb[i] == c->v[i].f[0]);
              }
              n++;
            }
  printf("%d state, grouping, map layer and RGB cases passed\n", n);
  const unsigned shapes[] = {1, 3, 4, 5, 6, 7, 8, 9, 10, 0};
  memcpy(icons + 0x7d0, shapes, sizeof shapes);
  wr64((uint64_t)callbacks + 0xf10, 0x710068bba0ULL);
  wr64((uint64_t)object + 8, (uint64_t)manager);
  wr64((uint64_t)object + 72, ~0ULL);
  manager[0x21c] = 2;
  auto render = [&](unsigned type, unsigned group, unsigned row,
                    unsigned expected) {
    kind = type;
    wr32((uint64_t)object + 56, row);
    auto before = reads;
    auto lastWrites = writes;
    x[0] = (uint64_t)object;
    f_710053bdc0(c);
    x[22] = x[0];
    x[28] = group;
    x[27] = (uint64_t)object;
    x[29] = x[31] + 512;
    wr64(x[31] + 80, (uint64_t)manager);
    wr64(x[31] + 112, 0x1234567800000000ULL);
    wr32(x[29] - 164, 77);
    memcpy((void *)(x[31] + 0xb0), pointXYZ, sizeof pointXYZ);
    memcpy((void *)(x[29] - 0x50), playerXYZ, sizeof playerXYZ);
    const float originXYZ[] = {-12, 73, -7};
    memcpy((void *)(x[29] - 0x80), originXYZ, sizeof originXYZ);
    wr64(x[31] + 0x20, (uint64_t)manager);
    wr64((uint64_t)manager + 0x508, 1);
    wr32(x[31] + 0x44, row);
    x[25] = 0x7100c2cb4dULL;
    bool drawn = marker(c);
    CHECK(drawn == (expected != 99));
    if (!drawn)
      return;
    CHECK(c->v[9].f[0] == 32 && c->v[8].f[0] == pointXYZ[1] - 73 &&
          c->v[10].f[0] == 37);
    CHECK(x[13] == expected && x[11] == 0xaaaaaaaaaaaaaaabULL);
    CHECK(x[10] ==
          (0x1234567800000000ULL | (group < 5 ? 77 : shapes[group - 5])));
    CHECK(reads == before + (type == 28) && writes == lastWrites);
    x[8] = (uint64_t)entry;
    storeMarker(c);
    CHECK(rd32((uint64_t)entry + 40) == expected);
    x[22] = (uint64_t)entry;
    x[20] = group;
    x[19] = (uint64_t)manager;
    wr64(x[19] + 0x830, 1);
    uint32_t paneID = 492;
    x[25] = (uint64_t)&paneID;
    x[27] = 0;
    frame = 99;
    drawMarker(c);
    checkStyle(expected, group < 5 ? 77 : shapes[group - 5]);
    CHECK(x[31] == (uint64_t)stack + 2048);
  };
  render(28, 7, 42, 0);
  x[0] = (uint64_t)object;
  f_710068bf70(c);
  CHECK(writes == 1 && exhausted[0] &&
        rd64((uint64_t)object + 88) == 0x710068bf50ULL);
  memset(palette, 0, sizeof palette);
  render(28, 7, 42, 2);
  render(28, 7, 43, 0);
  render(9, 7, 42, 3);
  render(9, 13, 42, 3);
  render(31, 9, 42, 0);
  for (int g = 0; g < 15; g++)
    if (g != 7 && g != 5)
      render(21, g, 42, 0);
  render(28, 7, 42, 2);
  x[0] = (uint64_t)object;
  c->v[0].f[0] = 119;
  f_710068bf50(c);
  render(28, 7, 42, 2);
  x[0] = (uint64_t)object;
  c->v[0].f[0] = 1;
  f_710068bf50(c);
  CHECK(writes == 2 && !exhausted[0] &&
        rd64((uint64_t)object + 88) == 0x710068bba0ULL);
  render(28, 7, 42, 0);
  exhausted[0] = 1;
  exhausted[1] = 0;
  render(28, 7, 42, 2);
  render(28, 7, 43, 0);
  exhausted[0] = 0;
  exhausted[1] = 1;
  render(28, 7, 42, 0);
  render(28, 7, 43, 2);
  puts("Native depletion, adjacent nodes, countdown, refresh, flag reload, RGB "
       "and group routing passed");
  alignas(16) unsigned char view[0x3000] = {}, groups[0x3000] = {},
                            list[256] = {}, node[160] = {}, bucket[40] = {},
                            skills[96] = {};
  wr64((uint64_t)areaRoot + 0xf20, (uint64_t)manager);
  wr32((uint64_t)manager + 0xf4b0, 123);
  wr64((uint64_t)manager + 0xf8f0, (uint64_t)bucket);
  wr64((uint64_t)manager + 0xf8f8, (uint64_t)bucket + 40);
  wr64((uint64_t)bucket, (uint64_t)node);
  wr64((uint64_t)bucket + 8, (uint64_t)node + 80);
  wr64((uint64_t)node, (uint64_t)object);
  wr64((uint64_t)list, (uint64_t)vtbl);
  list[0x71] = 1;
  for (unsigned off : {0x40, 0x320, 0x328, 0x330})
    wr64((uint64_t)view + off, (uint64_t)list);
  wr16((uint64_t)view + 0x2f80, 2);
  int16_t origin[] = {10, 20}, offset[] = {100, 200};
  float scale[] = {1, 2};
  auto area = [&](int expected, bool showPlayer = false, unsigned chestTint = 3) {
    areaGroup = 99;
    areaIcons = areaBinds = playerIcons = 0;
    auto prevWrites = writes, prevReads = reads;
    wr64((uint64_t)list + 0x40, (uint64_t)skills);
    wr64((uint64_t)list + 0x48, (uint64_t)skills + 96);
    x[0] = (uint64_t)view;
    x[1] = 0;
    x[2] = (uint64_t)groups;
    x[3] = (uint64_t)list;
    x[4] = (uint64_t)offset;
    x[5] = (uint64_t)scale;
    x[6] = (uint64_t)origin;
    x[7] = showPlayer;
    for (int i = 19; i < 30; i++)
      x[i] = i + 100;
    f_710053a7a0(c);
    for (int i = 19; i < 30; i++)
      CHECK(x[i] == i + 100);
    CHECK(x[31] == (uint64_t)stack + 2048 && writes == prevWrites);
    CHECK(reads == prevReads + (expected == 2 && kind == 28));
    CHECK(playerIcons == showPlayer);
    CHECK(areaBinds == areaIcons && areaIcons == (mixedLandmarks ? 2 : expected >= 0));
    if (expected < 0)
      return;
    CHECK(areaGroup == expected);
    if (kind == 21 && !discovered && !mixedLandmarks)
      checkStyle(8, shapes[expected]);
    else if (kind == 9)
      checkStyle(chestTint, shapes[expected]);
    else if (kind == 3 || kind == 4)
      checkStyle(mode, shapes[expected]);
    else
      checkStyle(kind == 28 && exhausted[0] ? 2 : 0, shapes[expected]);
  };
  wr32((uint64_t)object + 56, 42);
  mode = 0;
  memset(palette, 0, sizeof palette);
  for (layer = 0; layer < 4; layer++)
    for (active = 0; active < 2; active++) {
      bool shown = active && layer != 3;
      kind = 28;
      exhausted[0] = 0;
      area(shown ? 2 : -1);
      exhausted[0] = 1;
      area(shown ? 2 : -1);
      kind = 31;
      area(shown ? 4 : -1);
      for (skill = 0; skill < 4; skill++) {
        kind = 9;
        for (state = 0; state < 3; state++)
          area(!shown || state == 1 ? -1 : skill == 3 ? 8 : 2);
        for (unsigned other : {3, 4, 33, 37, 38}) {
          kind = other;
          area(shown && skill == 3 ? 8 : -1);
        }
      }
    }
  puts("280 area map cases passed including positions, colors, floor, skill, "
       "visibility and chest state");
  active = 1;
  layer = 0;
  for (mode = 0; mode < 2; ++mode) {
    kind = 3;
    skill = 0;
    area(mode ? 5 : -1);
    skill = 3;
    area(8);
    kind = 4;
    area(8);
  }
  mode = 0;
  for (float y : {-65.f, 0.f, 121.f})
    for (float delta : {50.f, 4.01f, 4.f, 0.f, -4.f, -4.01f, -75.f}) {
      playerXYZ[1] = y;
      pointXYZ[1] = y + delta;
      unsigned tint = delta > 4 ? 4 : delta < -4 ? 5 : 3;
      for (skill = 0; skill < 4; ++skill) {
        render(9, skill == 3 ? 13 : 7, 42, tint);
        for (state = 0; state < 3; ++state) {
          int group = state == 1 ? -1 : skill == 3 ? 8 : 2;
          area(group, true, tint);
          area(group, false);
        }
      }
      render(31, 9, 42, 0);
      area(4, true);
      render(28, 7, 42, 2);
      area(2, true);
    }
  frames = 12;
  state = 0;
  skill = 3;
  render(9, 13, 42, 5);
  area(8, true, 5);
  pointXYZ[1] = playerXYZ[1] + 10;
  render(9, 7, 42, 4);
  area(8, true, 4);
  area(8, false, 3);
  puts("Chest frames, fixed scale, height boundaries, player visibility and fallback passed");
  wr32((uint64_t)list + 0x58, 7);
  wr64((uint64_t)list + 0x38, (uint64_t)skills);
  wr32((uint64_t)skills, 7);
  skill = 0;
  kind = 21;
  for (frames = 12; frames <= 18; frames += 6)
    for (category = 0; category < 2; category++)
      for (discovered = 0; discovered < 2; discovered++) {
        layer = 2;
        CHECK(run(f_71003df160) == (discovered ? -1 : 5));
        if (!discovered)
          render(21, 5, 42, 8);
        cursorChecks = listAdds = 0;
        list[0x71] = 1;
        area(0);
        CHECK(cursorChecks == discovered && !listAdds);
        layer = 3;
        CHECK(run(f_71003df160) == -1);
        area(-1);
        layer = 2;
        menuGroup = 8;
        area(-1);
        menuGroup = 7;
        active = 0;
        area(-1);
        active = 1;
        list[0x71] = 0;
        area(0);
        CHECK(listAdds == discovered);
        CHECK(rd64((uint64_t)list + 0x40) == (uint64_t)skills + 24 * discovered);
        if (discovered)
          CHECK(rd32((uint64_t)skills) == destination);
        wr32((uint64_t)skills, 7);
      }
  frames = 18;
  list[0x71] = 1;
  discovered = 0;
  CHECK(run(f_71003df160) == -1);
  area(-1);
  discovered = 1;
  CHECK(run(f_71003df160) == 6);
  area(1);
  discovered = 0;
  category = 0;
  for (unsigned id : {1, 361}) {
    destination = id;
    render(21, 5, 42, 8);
    area(0);
  }
  for (unsigned id : {0, 362, 1045}) {
    destination = id;
    render(21, 5, 42, 99);
    area(-1);
  }
  destination = 42;
  kind = 44;
  area(-1);
  discovered = 1;
  area(0);
  render(44, 5, 42, 0);
  // Row 42 is a preview. Row 43 must remain the first selectable destination
  // and point at the second pane, even though they share the same icon group.
  alignas(16) unsigned char second[sizeof object];
  memcpy(second, object, sizeof object);
  wr32((uint64_t)second + 56, 43);
  wr64((uint64_t)node + 80, (uint64_t)second);
  wr64((uint64_t)bucket + 8, (uint64_t)node + 160);
  wr64((uint64_t)groups + 0x400, 0);
  mixedLandmarks = true;
  kind = 21;
  discovered = 0;
  list[0x71] = 0;
  listAdds = cursorChecks = 0;
  area(0);
  CHECK(listAdds == 1 && !cursorChecks);
  CHECK(rd64((uint64_t)list + 0x40) == (uint64_t)skills + 24);
  CHECK(rd32((uint64_t)skills) == 43 && rd32((uint64_t)skills + 16) == 1);
  puts("Green previews, discovery, destination list, cursor, layers, HUD, invalid IDs and native icons passed");
}
