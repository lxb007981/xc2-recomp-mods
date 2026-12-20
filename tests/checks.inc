#include <initializer_list>
unsigned kind, state, skill, filter, layer, mode;
unsigned exhausted[2], reads, writes;
unsigned areaGroup, areaIcons, areaColors, active = 1;
float areaRGB[3], pointXYZ[] = {20, 5, 30};
void guest_trap(const char *, uint64_t) { abort(); }
#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      printf("failed %s line %d type=%u state=%u skill=%u filter=%u layer=%u " \
             "mode=%u\n",                                                      \
             #expr, __LINE__, kind, state, skill, filter, layer, mode);        \
      exit(1);                                                                 \
    }                                                                          \
  } while (0)
void call_indirect(Ctx *c, uint64_t t) {
  CHECK(t == 99);
  c->x[0] = kind;
}
void mock(Ctx *c, unsigned f) {
  auto x = c->x;
  switch (f) {
  case 0x2c61c0:
    x[0] = active;
    return;
  case 0x2c64f0:
    x[0] = (uint64_t)pointXYZ;
    return;
  case 0x53be30:
    areaIcons++;
    areaGroup = x[2];
    CHECK(rd16(x[3]) == 120 && rd16(x[3] + 2) == 240);
    x[0] = 492;
    return;
  case 0x789b20:
    areaColors++;
    memcpy(areaRGB, (void *)x[1], 12);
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
    } else if (x[1] == 0x9a32 + 48)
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
              f_710053bf60(c);
              float red = c->v[0].f[0], green = c->v[1].f[0],
                    blue = c->v[2].f[0];
              if (kind == 9)
                CHECK(red == 1 && green == 0.625f && blue == 0.125f);
              else {
                x[0] = tint;
                old_710053bf60(c);
                CHECK(red == c->v[0].f[0] && green == c->v[1].f[0] &&
                      blue == c->v[2].f[0]);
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
    marker(c);
    CHECK(x[13] == expected && x[11] == 0xaaaaaaaaaaaaaaabULL);
    CHECK(x[10] ==
          (0x1234567800000000ULL | (group < 5 ? 77 : shapes[group - 5])));
    CHECK(reads == before + (type == 28) && writes == lastWrites);
    x[0] = x[13];
    f_710053bf60(c);
    auto r = c->v[0].f[0], g = c->v[1].f[0], b = c->v[2].f[0];
    if (expected == 2)
      CHECK(r == 0.34375f && g == r && b == r);
    if (expected == 3)
      CHECK(r == 1 && g == 0.625f && b == 0.125f);
    if (expected == 0)
      CHECK(r == 1 && g == 1 && b == 1);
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
    if (g != 7)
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
                            list[256] = {}, node[80] = {}, bucket[40] = {},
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
  auto area = [&](int expected) {
    areaGroup = 99;
    areaIcons = areaColors = 0;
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
    x[7] = 0;
    for (int i = 19; i < 30; i++)
      x[i] = i + 100;
    f_710053a7a0(c);
    for (int i = 19; i < 30; i++)
      CHECK(x[i] == i + 100);
    CHECK(x[31] == (uint64_t)stack + 2048 && writes == prevWrites);
    CHECK(reads == prevReads + (expected == 2 && kind == 28));
    CHECK(areaColors == areaIcons && areaIcons == (expected >= 0));
    if (expected < 0)
      return;
    CHECK(areaGroup == expected);
    if (kind == 9)
      CHECK(areaRGB[0] == 1 && areaRGB[1] == 0.625f && areaRGB[2] == 0.125f);
    else
      for (float v : areaRGB)
        CHECK(v == (kind == 28 && exhausted[0] ? 0.34375f : 1.0f));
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
}
