// Ported functions that other ported functions call. A call between two of them never leaves the host.
//
// What a function describes is in its own file. Where the original hands over the address of something on its stack, the
// function here takes or returns the values instead: a port has no guest stack.
#pragma once

#include "game.h"

namespace game {

struct Scene;

// 801232b8h. Does not return anything else.
enum { INSIDE = 1, OUTSIDE = 2 };

struct Vector {
    s32 x, y;
};

struct Point : View {
    static constexpr u32 c_size = 8;
    FIELD(s32, x, 0)
    FIELD(s32, y, 4)
    Vector value() const { return {x(), y()}; }
};

s32 triangleTest(Vector p, Vector a, Vector b, Vector c);

// 80121344h
s32 touchesShape(s32 x, s32 y, s32 count, Ptr<Shape> shapes);

// 80121580h
s32 blocked(s32 x, s32 y);

// 80147640h
struct History : View {
    static constexpr u32 c_size = 0x44;
    FIELD_ARRAY(u16, entries, 0)
    FIELD(u16, position, 0x40)
    FIELD(u16, count, 0x42)
};

s32 skipToChange(Ptr<History> history);

// 8011ce38h, 80127de0h, 80165cech: pad and what the game makes of it.
s16 inputMode();
bool acceptsButton(Ptr<Scene> scene, u32 action);
s16 padConfiguration();
u32 isPressed(u32 action, u32 buttons);

// 801218b0h
struct Slide {
    bool hit;
    s32 x, y;
};

Slide slide(s32 side, s32 x, s32 y, s32 endX, s32 endY, s32 fromX, s32 fromY, s32 toX, s32 toY);

// 801236a8h
struct Frame : View {
    static constexpr u32 c_size = 100;
    FIELD_ARRAY(u16, values, 0)
    FIELD_ARRAY(u8, tail, 96)
    FIELD(u16, flags, 98)
    FIELD_ARRAY(u8, bytes, 0)
};

s32 decodeFrame(Ptr<u8> data, Ptr<Frame> out, s32 offset);

// 8012cf68h. A character or a thing of the game; this is what more than one port knows about it.
struct Part : View {
    static constexpr u32 c_size = 244;
    FIELD_ARRAY(s16, matrix, 0x88)
    FIELD_ARRAY(s32, joint, 0x9c)
    FIELD(s32, x, 0xa8)
    FIELD(s32, z, 0xb0)
    FIELD_ARRAY(u16, angles, 0xc0)
};

struct Actor : View {
    static constexpr u32 c_size = 6336;
    FIELD(s16, kind, 0x04)
    FIELD(u16, number, 0x00)
    FIELD(u16, animation, 0x72)
    FIELD(u16, progress, 0x76)
    FIELD_PTR(Frame, frame, 0x7c)
    FIELD(u16, lift, 0x82)
    FIELD_ARRAY(Part, parts, 0x88)
    FIELD(u32, attack, 0x174c)
    FIELD(u32, hitBy, 0x1750)
    FIELD(u32, nextHitBy, 0x1754)
    FIELD(u16, hitDelay, 0x176c)
    FIELD(u16, wasHit, 0x176e)
    FIELD(u16, nextHit, 0x1770)
    FIELD(u16, hitDirection, 0x1772)
    FIELD(u16, hitter, 0x1774)
    FIELD(u16, hitterAnimation, 0x1776)
    // Which way each of the four actors is from this one: a halfword every 8 bytes.
    s16 bearing(s32 other) const { return read<s16>(base + 0x1792 + other * 8); }
    FIELD_ARRAY(s32, position, 0x17c8)
    FIELD_ARRAY(s32, push, 0x17ec)
    FIELD_ARRAY(s32, motion, 0x17f8)
    FIELD(s32, floor, 0x180c)
    FIELD(u16, heading, 0x1814)
    FIELD(u16, held, 0x181c)
    FIELD(u16, pressed, 0x181e)
    FIELD(u16, released, 0x1820)
    FIELD(u32, flags, 0x1858)
    FIELD(u16, state, 0x185c)
};

// There are four, one after the other; the first is the player.
const Ptr<Actor> c_actors{0x801c1778};

s16 mapPartIndex(Ptr<Actor> actor, s16 part);
void updateFrameEvent(Ptr<Actor> actor);
s32 testHitsBetween(Ptr<Actor> a, Ptr<Actor> b, s32 oneWay);
void stepToward(Ptr<s32> from, Ptr<s32> to, Ptr<u16> out, s32 steps);

// 8012cf4ch, 801266e0h, 801440cch, 80144128h, 8011c38ch: too short for a row, each is described with the function it came with.
s16 wrapAngle(s16 angle);
void setZone(s16 zone);
void setFlag17(Ptr<Actor> actor);
void setFlag17OnAll();
void clearFlag17(Ptr<Actor> actor);
s32 sceneState();
void clearFlag17OnAll();
s16 sortOthers(Ptr<Actor> actor);
s32 stateClass(Ptr<Actor> actor);
void setHandler(Ptr<u8> thing, u32 handler);
s32 turnHeading(Ptr<Actor> actor, s16 divisor, u16 target);

// The room being played, at 801af308h as far as seen.
struct Scene : View {
    static constexpr u32 c_size = 0xaec;  // at least
    FIELD(u8, zones, 0x10)
    FIELD(u8, zone, 0x11)
    FIELD(u32, zoneData, 0x14)
    FIELD(u32, events, 0x2c)
    FIELD(u32, requests, 0x3c)
    FIELD(u32, flags, 0xae8)
};

const Ptr<Scene> c_scene{0x801af308};

// 801239f8h, 801251f4h: short ones.
void requestShade();
void dropShadeRequest();
void resetCounter();

// 80126200h, 80125fach, 801291dch, 801251b4h, 80129af4h. The ones with an unnamed or a leftover argument pass on registers their callers don't set.
s32 isAllowed(Ptr<Scene> scene);
void startEvent(Ptr<Scene> scene, u32 function, s16 freezes, u32 leftover);
void closeMenu(Ptr<Scene> scene);
void startOnce(u32, u32, u32, u32 leftover);
s16 runScriptAt(u32 script, Ptr<u32> place, u32 what);

// 8016571ch, 8016573ch
u32 forward1(u32 a, u32 b, u32 c, u32 d);
u32 forward2(u32 a, u32 b, u32 c, u32 d);

// 8012386ch, 801238fch
void setShade(u8 shade);
s16 exchangeSetting(s16 value);

// 80128600h
struct Bits : View {
    static constexpr u32 c_size = 0x6f8;  // at least
    FIELD(s32, current, 0)
    FIELD_ARRAY(u32, groups, 0x698)
};

s32 testBit(Ptr<Bits> bits, s16 number);
s32 chooseRow(Ptr<Bits> bits, s32 which);

// 8012a18ch
struct Item : View {
    static constexpr u32 c_size = 8;
    FIELD(u16, kind, 0)
    FIELD(u16, other, 2)
    FIELD(u16, x, 4)
    FIELD(u16, y, 6)
    FIELD_ARRAY(u16, halves, 0)
};

struct Layout : View {
    FIELD(u16, left, 0x00)
    FIELD(u16, top, 0x02)
    FIELD(s16, width, 0x06)
    FIELD(u16, count, 0x10)
    FIELD(u16, x, 0x12)
    FIELD(u16, y, 0x14)
    FIELD(u16, style, 0x16)
    FIELD(u16, page, 0x1c)
    FIELD(s16, breakAt, 0x20)
    FIELD(s16, breakHere, 0x22)
    FIELD(s16, start, 0x24)
    FIELD_PTR(Item, items, 0x28)
};

constexpr Layout c_layout{{0x801afec0}};
// 80129b74h: what a question was answered with, the halfword at +1ah of the same structure.
inline s16 lastAnswer() { return read<s16>(0x801afeda); }

void wrapLine();

// 8012b784h
u32 allocateFromEnd(s32 size);

// 8012c284h
struct Player : View {
    static constexpr u32 c_size = 0x18;
    FIELD(u16, remaining, 0x04)
    FIELD(s16, index, 0x06)
    FIELD(u32, sequence, 0x10)
    FIELD(u32, picture, 0x14)
};

void loadStep(Ptr<Player> player);

// 8012c74ch
struct Sprite {
    u32 entry;
    u16 x, y;
    u8 u, v;
    u16 width, height;
    u8 colour[3];
    u16 palette, page;
};

void queueSprite(const Sprite& sprite);

// 8012dd18h, 8012decch
struct Rotation : View {
    static constexpr u32 c_size = 8;
    FIELD(u16, x, 0)
    FIELD(u16, y, 2)
    FIELD(u16, z, 4)
};

void pickNearestRotation(Ptr<Rotation> from, Ptr<Rotation> to);
void turnToward(Ptr<Rotation> target, Ptr<Rotation> current, s16 step, s16 total, s32 nearest);

// 801451a8h
void copyLights(Ptr<u8> thing, Ptr<u8> lights);

// 801657b8h
void raiseLevel(s32 pair, s32 which, s32 level);

// Seven records of 24 bytes; three functions use a halfword each of them.
struct Stock : View {
    static constexpr u32 c_size = 24;
    FIELD(s16, second, 12)
    FIELD(s16, first, 20)
};

const Ptr<Stock> c_stock{0x801bfbe8};

// The table claimEntry (8012ca08h) searches.
struct Entry : View {
    static constexpr u32 c_size = 24;
    FIELD(s16, id, 0)
    FIELD(u32, a, 4)
    FIELD(u16, b, 8)
    FIELD(u32, start, 12)
    FIELD(u32, end, 16)
    FIELD(u32, e, 20)
};

const Ptr<Entry> c_entries{0x801bc7a0};

// Sound: a bank has the number of its samples at +2 and at +4 the address of its notes.
struct Note : View {
    static constexpr u32 c_size = 6;
    FIELD(u8, tone, 0)
    FIELD(u8, program, 1)
    FIELD(u8, key, 2)
    FIELD(u8, volume, 4)
};

struct Bank : View {
    static constexpr u32 c_size = 8;
    FIELD(s16, samples, 2)
    FIELD_PTR(Note, notes, 4)
};

u8 scale127(u8 a, u8 b);

struct Stereo {
    s16 left, right;
};

Stereo panned(s16 position, s16 volume);
s16 nextVoice(s32 wanted);
s16 playNote(Ptr<Bank> bank, u8 tone, u8 program, u8 key, u8 left, u8 right, s32 voice);
s16 playBankNote(Ptr<Bank> bank, s32 number, s32 voice);
// placeSound (80130each) with the place as values.
void placeSoundAt(s16 x, s16 z, s16 volume, Ptr<s16> left, Ptr<s16> right);

// The rest is in the order of the functions' addresses.
s32 fadeUp(s16 target, s16 from, s16 steps);
s32 fadeDown(s16 target, s16 from, s16 steps);

// 80121a88h, with the place as a value.
struct Crossing {
    s32 result;
    s16 x, y;
};

Crossing crossingOf(s16 x0, s16 y0, s16 x1, s16 y1, s16 ax, s16 ay, s16 bx, s16 by);
u32 room();
void measureRoom();
void clearBank(Ptr<Bank> bank);
s16 playBank(Ptr<Bank> banks, s16 which, s16 number, s16 voice);
s16 playNoteAt(Ptr<Bank> bank, u8 tone, u8 program, u8 key, s32 voice, s16 x, s16 z, s16 volume);
void playSound3();
s16 selectedValue();
void limitDrawing(s16 which);
void clearHandlers();
s16 damageOf(u32 hit);
void resetLights(u32 actor);
s16 timesTwoHundred();
void drainGauge(Ptr<u8> gauges, Ptr<u8> actor);
s32 countDown(Ptr<u8> meter, Ptr<Actor> actor);
void setHealth(Ptr<Actor> actor, u16 health, u32, u32 leftover);
void startPattern(u32 pattern);
void hurt(Ptr<Actor> actor, s16 amount, u32, u32 leftover);
s32 isInSpecialAnimation(Ptr<Actor> actor);
s32 canBeHit(Ptr<Actor> actor);
u32 firstWall(s16 x, s16 z, Ptr<s16> toX, Ptr<s16> toZ);
void raiseGauge(u32 amount);
s16 pickTargets(s16 kind, s16 onlyLook);
s32 isActive(Ptr<Actor> actor);

// What the movie player knows about the movie, at the address in the word at 801c0018h. A frame is decoded in upright slices, each sent to video memory by itself,
// and there are two places for whole frames, taken in turn.
struct Movie : View {
    static constexpr u32 c_size = 112;  // at least
    // Rectangles: x, y, width and height. The two places, and then the slice being decoded.
    FIELD_ARRAY(u16, places, 0)
    FIELD_ARRAY(u16, slice, 16)
    // Two of each, taken in turn: what the frame is unpacked to, and the pictures of its slices.
    FIELD_ARRAY(u32, codes, 24)
    FIELD_ARRAY(u32, pictures, 32)
    FIELD(u32, code, 40)
    FIELD(u32, picture, 44)
    FIELD(u32, place, 48)
    FIELD(u32, decoded, 52)
    FIELD(u32, frames, 108)
};

inline Movie movie() { return {read<u32>(0x801c0018)}; }
void selectBuffer(s32 which);
s32 isBusy();
void setVolume(s32 volume);
void runPending(Ptr<Scene> scene);
void playSound4();
void playSound5();
s32 slideAroundCircle(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape);
s32 distance(Ptr<s32> a, Ptr<s32> b, Ptr<s32> out);
u32 nextMovieFrame();
void placeCharacter(s32 character);
u32 takeBrackets(u32 text, u32 out);
s32 number(u32 text);
s16 actorEntry(Ptr<Scene> scene, s16 which);
s32 eventApplies(u32, Ptr<u32> event, u32 cause);
void endEvent(Ptr<Scene> scene);
s32 startAction(Ptr<Scene> scene, u32 which, u32 how, u32 leftover);
void placeLights(u32 actor, u32 lights);
// What placeLights does, with the place the distance is measured from and the one the direction is from: three words each.
void placeLightsFrom(u32 lights, Ptr<s32> from, Ptr<s32> middle);
// Three pieces of drawActor (801321dch): for one part, with the matrix and the place of the part given second, into a place in the ordering table; and what goes before and after.
void drawPart(u32 part, u32 placed, u32 table, bool lit, s32 squareSize = 52);
// Two matrices together, from the same function: see there.
void combineInto(u32 a, u32 matrix, u32 place, u32 out);
void keepWorkingMemory();
void restoreWorkingMemory();
u32 halve(u32 n);
s32 decodeAnimation(Ptr<u8> data, Ptr<Frame> out);
void settlePose(u32 actor);
void poseActor(Ptr<Actor> actor);
void startFrames(u32 actor, u32 frames);
// 8012d2b4h, 8012d520h and 8012d0bch, each a bit different.
s32 changeAnimation(u32 actor, u32 number, bool stops, bool blends, s32 first = 68);
// The three by name: setAnimation, setNextAnimation and cutToAnimation.
inline void giveAnimation(u32 actor, s16 number) { changeAnimation(actor, number, true, true); }
inline void giveNextAnimation(u32 actor, s16 number) { changeAnimation(actor, number, false, true); }
inline void giveAnimationAtOnce(u32 actor, s16 number) { changeAnimation(actor, number, true, false); }
void textureOf(s32 mode, u32 place, u32 out);
s16 dropFirstKind(u32 banks);
void placeActor(u32 actor, u32 step);
s16 uploadPictureAsIs(u32 file, u16 palette, s16 count, u32 out);
s16 uploadPackedPicture(u32 packed, u16 palette, s16 count, u32 out);
void placeThing(u32 thing);
void lightThingWhole(u32 thing);
void drawThing(u32 parts, s16 count, s32 depth, u32 separate);
void addShape(u32, u32 list, Ptr<u32> shape);
s32 loadModel(u32 model, u32 file, s16 count, s16 x, s16 y, u32 palette);
void drawYesNo(u32 box, u32 x, u32 y);
s32 answerYesNo(u32 box);
s32 scaled(s32 kind, s32 value);
void rectangleOf(u32 sequence, s32 which, u32, u32, u32 out);
u32 next16(u32 reader);
u32 next8(u32 reader);
u32 addressOf(u32 reader);
void moveOn(u32 reader, s32 bytes);
s32 uploadRow(s32 palette, u32 count, u32 colours);
s32 banksOfFirstKind(u32 banks);
u32 fileIn(u32 pack, s32 number);
void lightActor(u32 actor);
void drawActor(u32 actor, s32 depth, u32 lit);
void lightThing(u32 thing);
s32 keepOut(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y);
u32 uploadPage(u32 pixels, s32 mode, s32 blend, s32 x, s32 y, s32 width, s32 height);
s32 uploadColours(u16 palette, s32 offset, u32 colours, s32 count);
void unpack(Ptr<u8> packed, Ptr<u8> out);
s32 buildModel(u32 model, u32 data, s16 count, u32 page, u32 palette);
s32 buildItem(u32 parts, u32 data, s16 count, u16 page, u32 palette, u32 blended);
s32 loadBank(u32 file, u32 notes, s16 kind, u32 bank, u32 memory);
void drawParts(u32 group, u32 entry);
u32 createPlayer(u32 sequence, s16 index, u32 c, u32 d);
u32 startLoading(u32 archive, u32 number, u32 to);
// 8012890ch. A picture file: at +4 its kind, and at +8 how far behind that the pixels are, with x, y, width and height at +4 to +0ah and the texels at +0ch.
u32 uploadPicture(u32 file, s16 x, s16 y, u16 palette, s16 count);
inline u32 pixelsOf(u32 file) { return file + 8 + read<u32>(file + 8); }
s16 pictureInfo(u32 file, u16 page, u32 out);
s32 pushBlock(u32 start);
s32 loadSamples(u32 head, u32 body, s16 number);
u32 sizeOfItem(Ptr<u32> offsets, s16 index, s16 count, u32 end);
// One part of a model, of 8013a704h: builds its primitives where memory says, and moves both on behind what was used.
void buildPart(u32& data, u32& memory, u32 part, u32 blended, u16 page, u32 palette);
// The same without the last step, filling in the four lots drawActor draws from.
void buildShapes(u32& data, u32& memory, u32 part, u32 blended, u16 page, u32 palette);
void combineMatrices();
s32 quarterAtLeast12(s32 value);
s32 slideOffBox(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape);
s32 slideOffTriangle(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape);
s32 slideOffCircle(s32 fromX, s32 fromY, Ptr<s32> x, Ptr<s32> y, Ptr<Shape> shape);
void addLight(u32 actor, Ptr<s32> place, Ptr<u8> colour, s32 range);
s16 detach(Ptr<u8> actor, s16 slot);
s32 upload(u32 where, u32 pixels);
void claimLoader();
void placePart(u32, u32 part);
void unpackFrame();
void finishMovieFrame();

// Things that are not actors, ten at least, one after the other from 801c7ac0h on.
struct Thing : View {
    static constexpr u32 c_size = 2584;
    FIELD(u32, scale, 0x998)
    FIELD(u16, shown, 0x99e)
    FIELD_ARRAY(s32, place, 0x9cc)
    FIELD_ARRAY(s32, push, 0x9d8)
    FIELD_ARRAY(s16, angles, 0x9f0)
    FIELD(u32, handler, 0xa14)
};

const Ptr<Thing> c_things{0x801c7ac0};

// What a frame is drawn with, two in turn, 120 bytes each: Sony's DRAWENV, the DISPENV at +5ch and the address of the ordering table at +70h.
struct Buffer : View {
    static constexpr u32 c_size = 120;
    FIELD_ARRAY(u16, area, 0)
    FIELD_ARRAY(u8, background, 25)
    FIELD(u8, in24Bits, 109)
    FIELD(u32, table, 112)
};

inline Buffer drawnBuffer() { return {read<u32>(0x801eb578)}; }

// Library functions, which stay in the guest. The names are Sony's where the code matched its libraries.
namespace library {

inline s32 squareRoot0(s32 value) { return call<s32>(0x80177830, value); }
// Voice, samples, program, tone, note, fine, left and right.
inline s16 keyOnV(s16 voice, s16 samples, s16 program, s16 tone, s16 note, s16 fine, s16 left, s16 right) {
    return call<s16>(0x8016ce70, voice, samples, program, tone, note, fine, left, right);
}
inline s16 keyOffV(s16 voice) { return call<s16>(0x8016d1cc, voice); }
inline s16 pitchBend(s16 voice, s16 samples, s16 program, s16 note, s16 bend) {
    return call<s16>(0x8016d240, voice, samples, program, note, bend);
}
// 4096 to a turn, and 4096 for one.
inline s32 rsin(s32 angle) { return call<s32>(0x801776c0, angle); }
inline s32 rcos(s32 angle) { return call<s32>(0x80177790, angle); }
inline s32 rand() { return call<s32>(0x8017d610); }
inline s32 ratan2(s32 y, s32 x) { return call<s32>(0x80178820, y, x); }
inline s16 seqOpen(u32 address, s16 samples) { return call<s16>(0x801684b0, address, samples); }
inline void seqPlay(s16 sequence, s32 mode, s32 loops) { call(0x8016a910, sequence, mode, loops); }
inline void seqStop(s16 sequence) { call(0x8016c210, sequence); }
inline void seqClose(s16 sequence) { call(0x801682ac, sequence); }
inline void setMasterVolume(s16 left, s16 right) { call(0x8016af90, left, right); }
inline void addPrim(u32 table, u32 primitive) { call(0x8017d2a0, table, primitive); }
// Whether a primitive's texture is taken as it is, without its colour.
inline void setShadeTexture(u32 primitive, s32 asItIs) { call(0x8017d310, primitive, asItIs); }
// Turns a primitive into a textured quadrilateral, or a line with a colour at each end.
inline void setShadedQuad(u32 primitive) { call(0x8017d3a0, primitive); }
inline void setQuad(u32 primitive) { call(0x8017d360, primitive); }
// A textured one with a colour at each corner.
inline void setShadedTexturedQuad(u32 primitive) { call(0x8017d3c0, primitive); }
inline void setTexturedQuad(u32 primitive) { call(0x8017d380, primitive); }
// SetSprt: a textured rectangle.
inline void setSprite(u32 primitive) { call(0x8017d3e0, primitive); }
inline void setShadedLine(u32 primitive) { call(0x8017d400, primitive); }
inline u16 paletteAt(s32 x, s32 y) { return call<u32>(0x8017d280, x, y); }
// Whether what is drawn from there on gets the mask bit.
inline void setMask(u32 packet, s32 on) { call(0x8017d480, packet, on); }
inline void setDrawMode(u32 packet, s32 toScreen, s32 dither, u16 page, u32 window) { call(0x8017d4b0, packet, toScreen, dither, u32(page), window); }
inline void setSemiTrans(u32 primitive, s32 on) { call(0x8017d2e0, primitive, on); }
// Fills in a primitive that limits drawing to a rectangle: x, y, width and height, four halfwords.
inline void setDrawArea(u32 primitive, u32 rectangle) { call(0x80179aa8, primitive, rectangle); }
inline void vabClose(s16 samples) { call(0x80171840, samples); }
// The address a bank of samples has in the memory of the SPU, by what the library notes for it, and the function that gives that memory back.
inline u32 samplesAt(s16 samples) { return call<u32>(0x8016ce20, samples); }
inline void spuFree(u32 address) { call(0x80166040, address); }
inline void seqSetVolume(s16 sequence, s16 left, s16 right) { call(0x8016c780, sequence, left, right); }
inline void voiceSetVolume(s16 voice, s16 left, s16 right) { call(0x8016d7ec, voice, left, right); }
inline void setSerialAttribute(u8 source, u8 attribute, u8 mode) { call(0x8016ab50, source, attribute, mode); }
inline void setSerialVolume(u8 source, s16 left, s16 right) { call(0x8016c270, source, left, right); }
// Four bytes: how loud the disc's left is on the left and on the right, and its right on the right and on the left.
inline s32 cdMix(u32 volumes) { return call<s32>(0x801735a8, volumes); }
// The next whole frame of a movie read from the disc: puts the addresses of its data and of its header in two words. Returns 0 when there is one.
inline s32 streamNext(u32 data, u32 header) { return call<s32>(0x80176900, data, header); }
inline u32 stringFind(u32 text, s32 character) { return call<u32>(0x8017d5e0, text, character); }
inline s32 stringToNumber(u32 text) { return call<s32>(0x8017d570, text); }
inline void clearTable(u32 table, s32 entries) { call(0x80179208, table, entries); }
inline void drawTable(u32 last) { call(0x80179310, last); }
inline void putDrawEnvironment(u32 environment) { call(0x80179380, environment); }
inline void putDisplayEnvironment(u32 environment) { call(0x8017954c, environment); }
inline s32 drawSync(s32 mode) { return call<s32>(0x80178d1c, mode); }
inline s32 loadImage(u32 rectangle, u32 pixels) { return call<s32>(0x80178fc8, rectangle, pixels); }
inline s32 storeImage(u32 rectangle, u32 pixels) { return call<s32>(0x80179028, rectangle, pixels); }
inline u32 loadPage(u32 pixels, s32 mode, s32 blend, s32 x, s32 y, s32 width, s32 height) { return call<u32>(0x8017d150, pixels, mode, blend, x, y, width, height); }
inline void multiplyMatrix(u32 a, u32 b, u32 out) { call(0x80177b70, a, b, out); }
inline void applyMatrix(u32 matrix, u32 vector, u32 out) { call(0x80177de0, matrix, vector, out); }
inline void rotateX(s32 angle, u32 matrix) { call(0x801780e0, angle, matrix); }
inline void rotateZ(s32 angle, u32 matrix) { call(0x80178420, angle, matrix); }
// One that changes nothing.
inline void resetMatrix(u32 matrix) { call(0x80187420, matrix); }
inline s32 projectTriangle(u32 a, u32 b, u32 c, u32 outA, u32 outB, u32 outC, u32 p, u32 flag) {
    return call<s32>(0x80177fd0, a, b, c, outA, outB, outC, p, flag);
}
inline void rotateY(s32 angle, u32 matrix) { call(0x80178280, angle, matrix); }
inline void setRotation(u32 matrix) { call(0x80177f40, matrix); }
// From space to the screen, with the matrix in the GTE. Returns a quarter of the depth.
inline s32 projectPoint(u32 point, u32 out, u32 p, u32 flag) { return call<s32>(0x80177fa0, point, out, p, flag); }
// Commands to the drive, by Sony's numbers. 0 means it has to be asked again.
inline s32 cdControl(u32 command, u32 parameter, u32 result) { return call<s32>(0x8017345c, command, parameter, result); }
// How far away the picture is that the GTE projects onto.
inline s32 screenDistance() { return call<s32>(0x80177f90); }
inline void setTranslation(u32 matrix) { call(0x80177f70, matrix); }
inline void rotateAndTranslate(u32 vector, u32 out, u32 flags) { call(0x80178030, vector, out, flags); }
// The four corners of a square, from space to the screen. Returns a quarter of the average depth.
inline s32 projectSquare(u32 a, u32 b, u32 c, u32 d, u32 outA, u32 outB, u32 outC, u32 outD, u32 p, u32 flag) {
    return call<s32>(0x80178060, a, b, c, d, outA, outB, outC, outD, p, flag);
}
inline u16 texturePage(s32 mode, s32 blend, s32 x, s32 y) { return call<u32>(0x8017d240, mode, blend, x, y); }
inline void movieInterrupt() { call(0x801769e0); }
inline void movieFree(u32 frame) { call(0x80176810, frame); }
inline void movieDecode(u32 frame, u32 codes) { call(0x8017e880, frame, codes); }
inline void movieSend(u32 codes, s32 mode) { call(0x8017e328, codes, mode); }
inline void movieReceive(u32 picture, s32 words) { call(0x8017e3a4, picture, words); }
inline s16 vabOpenHead(u32 head, s16 samples) { return call<s16>(0x801718f0, head, samples); }
inline s16 vabTransferBody(u32 body, s16 samples) { return call<s16>(0x801720c0, body, samples); }
inline s16 vabTransferCompleted(s16 wait) { return call<s16>(0x80172270, wait); }

// These aren't Sony's, as far as I can tell: a layer between them and the game. There is a stack of matrices, whose top is where the word at 801eb560h says; the first two change the top one.
inline void moveMatrix(s32 x, s32 y, s32 z) { call(0x801877a4, x, y, z); }
inline void turnMatrix(u32 angles) { call(0x80187a08, angles); }
// Around an axis, 'x', 'y' or 'z', and by percents.
inline void turnMatrixAround(s32 angle, char axis) { call(0x80187bf8, angle, axis); }
inline void scaleMatrix(s32 x, s32 y, s32 z) { call(0x80187984, x, y, z); }
inline void copyMatrix(u32 out) { call(0x80187320, out); }
inline void pushMatrix() { call(0x80187350); }
inline void popMatrix() { call(0x801873b8); }
// 0 stands for the matrix that changes nothing.
inline void loadMatrix(u32 matrix) { call(0x80187294, matrix); }
inline void anglesOf(u32 out, u32 matrix) { call(0x80187d5c, out, matrix); }
// One of three lights: where it comes from and its colour, and whether it is on.
inline void setLight(s32 light, s32 x, s32 y, s32 z, s32 red, s32 green, s32 blue) { call(0x8018879c, light, x, y, z, red, green, blue); }
inline void switchLight(s32 light, s32 on) { call(0x80188860, light, on); }
// How wide the view is, and something else.
inline void setLens(s32 wide, s32 other) { call(0x8018842c, wide, other); }
// The size of a file of an archive, up to a whole sector.
inline s32 sizeOfFile(u32 archive, u32 number) { return call<s32>(0x8018e604, archive, number); }
// Memory from the heap, by its size.
inline u32 allocate(u32 size) { return call<u32>(0x801855b4, size); }
inline void lookFrom(s32 x, s32 y, s32 z, s32 toX, s32 toY, s32 toZ, s32 last) { call(0x801885c8, x, y, z, toX, toY, toZ, last); }
inline void setColour(u8 red, u8 green, u8 blue) { call(0x80188754, red, green, blue); }
inline void setAmbientLight(u8 red, u8 green, u8 blue) { call(0x8018877c, red, green, blue); }
inline s32 isLightOn(s32 light) { return call<s32>(0x8018891c, light); }
inline void sortShapes(u32 part) { call(0x8018b320, part); }
// Sony's again. A picture in the format TIM: where it is, and then what is in it, five words: the kind, the addresses of the rectangle of its colours and of the colours, and of the rectangle of its pixels and of the pixels.
inline void openTim(u32 file) { call(0x8017b8d0, file); }
inline u32 readTim(u32 out) { return call<u32>(0x8017b8e0, out); }
inline s32 vSync(s32 mode) { return call<s32>(0x80172350, mode); }
// Everything that has to happen between two frames, and whether files can be read now.
inline void finishFrame() { call(0x80185a7c); }
inline s32 filesReady() { return call<s32>(0x8018f254); }
// Goes on with the other tasks, and comes back in the next frame. What $a0 to $a3 have after it is theirs.
inline void nextFrame() { call(0x8018539c); }
// The same for something that callInTask has a task call: it goes on in the next frame. The other task's own turn comes in between.
inline void nextCall() { call(0x80184f24); }
// Has no task call anything any more, and ends the tasks given, one bit for each, but not the one that asks.
inline void forgetCalls() { call(0x80184cf0); }
inline void endTasks(u32 tasks) { call(0x80185334, tasks); }
inline void release(u32 memory) { call(0x801856dc, memory); }
inline s32 lengthOf(u32 text) { return call<s32>(0x8017d5d0, text); }
inline void fill(u32 to, s32 value, u32 size) { call(0x8017d600, to, value, size); }
// 0 when the two texts are the same.
inline s32 compareTexts(u32 a, u32 b) { return call<s32>(0x8017d5a0, a, b); }
// Looks a file up on the disc by its name: where it is, its size and its name go to the 24 bytes at out. Returns 0 when it isn't there.
inline u32 searchFile(u32 out, u32 name) { return call<u32>(0x80174dc0, out, name); }
inline u32 startReading(u32 archive, u32 number, u32 to, u32 whenDone) { return call<u32>(0x8018e484, archive, number, to, whenDone); }
inline u32 readFile(u32 archive, u32 number, u32 to) { return call<u32>(0x8018e418, archive, number, to); }
// Writes a text with one number in it.
inline void format(u32 out, u32 text, s32 value) { call(0x8017d630, out, text, value); }
// Fills a rectangle of video memory with one colour.
inline void clearImage(u32 rectangle, u8 red, u8 green, u8 blue) { call(0x80178ea0, rectangle, red, green, blue); }
// Sound that is read from the disc while it plays. These aren't Sony's: one starts from a list of them and a number in it, and the result stands for it in the others.
inline u32 openStream(u32 list, u32 number) { return call<u32>(0x80190658, list, number); }
inline void playStream(u32 stream, u32 how) { call(0x80190748, stream, how); }
inline void closeStream(u32 stream) { call(0x8019087c, stream); }
// Whether it plays, and whether it is on its way there or plays.
inline s32 isStreamPlaying(u32 stream) { return call<s32>(0x8019092c, stream); }
inline s32 isStreamBusy(u32 stream) { return call<s32>(0x80190920, stream); }
// Only ever given a text without anything to fill in.
inline void print(u32 text) { call(0x8017d620, text); }
// Makes a running task call something, or starts one; the arguments are those of startTask.
inline s32 callInTask(u32 function, s32 slot, u32 a, u32 b) { return call<s32>(0x80184d00, function, slot, a, b); }
// Starts a task: the function to run, a slot from 1 to 15, or 0 for the first free one, or negative for the last, and two arguments for it.
// Returns the slot, or 0.
inline s32 startTask(u32 function, s32 slot, u32 a, u32 b) { return call<s32>(0x801851e8, function, slot, a, b); }

}  // namespace library

// What readTim (8017b8e0h) fills in.
struct Tim : View {
    static constexpr u32 c_size = 20;
    FIELD(u32, coloursAt, 4)
    FIELD(u32, colours, 8)
    FIELD(u32, pixelsAt, 12)
    FIELD(u32, pixels, 16)
};

// What the functions that give an actor an animation share. How fast it goes, +74h, is usually the second word's low half of what the word at +84h points at.
inline void takeUsualSpeed(u32 actor) { write<u16>(actor + 0x74, read<u16>(read<u32>(actor + 0x84) + 4)); }
// Which frame of the animation an actor is at, from 0. The original divides by 100 the way that is only right without a remainder.
inline s32 frameNumber(u32 actor) { return s32((read<u32>(actor + 0x7c) - read<u32>(actor + 0x78)) * 0xc28f5c29) >> 2; }
// At that frame, and in the first tenth of the time it takes.
inline bool reaches(u32 actor, s32 frame) { return frameNumber(actor) == frame && read<s16>(actor + 0x76) / 10 % 10 == 0; }
// Starts a task for something to be seen, in any free slot, unless there are six, by the halfword at 80193250h, which counts them.
inline void startCounted(u32 function, s32 a, u32 b) {
    Ref<s16> count{0x80193250};
    if (count < 6 && library::startTask(function, 0, a, b) > 0) count += 1;
}
// The same for a caller that goes on with what is in $a3.
inline void startCounted(u32 function, s32 a, u32 b, u32& a3) {
    if (read<s16>(0x80193250) >= 6) return;
    startCounted(function, a, b);
    a3 = leftoverA3();
}
// The library's rand, with what the caller has in $a3, and what is there behind it.
inline s32 randKeeping(u32& a3) {
    const s32 value = call<s32>(0x8017d610, 0, 0, 0, a3);
    a3 = leftoverA3();
    return value;
}
void animate(Ptr<Actor> actor);
void moveActor(u32, u32 actor);
void stand(u32 actor);
void layOutText();
s32 stepText(u32, u32, u32, u32 leftover);
s16 askYesNo(u32 box, s16 x, s16 y);
void drawText();
void keepPicture();
void restorePicture();
void buildScreens();
void fadeQuad(Ptr<u8> quad, s16 step);
void prepareSprites(u32 slots, s16 page);
s32 chooseOther(u32, s16 which);
s16 moveChoice(u32, s16 count, s16 forced);
void resetEntry(u32, s16 which);
s32 slideWindows();
void drawIconStrip(u32, u32 slots, s16 selected, s16 count);
void drawItems(u32 menu, u32 icons, s16 count, s16 chosen, s16 all);
void drawOthers(u32, u32 icons, Ptr<s16> pictures, s16 count, s16 chosen, s16 all);
void moveWindow(u32, Ptr<s16> stage);
void dismissMenu(Ptr<Scene> scene, u32, u32, u32 leftover);
u32 findItem(s32 number);
u32 isMarked(u32 bits, s32 number);
void drawMenuPicture(u32, u32 picture, u16 x, u16 y, u16 clut);
void addItem(u32 scene, s32 number);
s32 takeChoice(s16 which);
void setPiecesColour(u8 red, u8 green, u8 blue);
void projectOnto(Ptr<s32> axis, Ptr<s32> v, Ptr<s32> out);
s32 crossesEdge(s32 ax, s32 ay, s32 bx, s32 by, s32 fromX, s32 fromY, s32 toX, s32 toY, Ptr<s32> x, Ptr<s32> y);
void clearBitIn(u32 bits, s16 number, s16 group);
void playMovie65();
void playMovie6();
void queueFullPicture(s16 page);
void startRumble(u32 first, u32 second);
s16 playBankNoteAt(Ptr<Bank> bank, s32 number, s32 voice, s16 x, s16 z);
void startStream(u32, u32 number);
// 80130a38h, with the word of the record as a number.
s16 playActorSound(Ptr<s16> actor, u32 which);
s32 turnToPlayer(Ptr<u16> heading, s16 slowness, s16 most, Ptr<s16> place);
void prepareDiscScreen(s16 which);
void loadDiscPictures();
s32 stopDisc();
s32 whichDisc();
s32 measureTurn(u32 actor, s32 target);
s32 startTurn(u32 actor, s16 angle);
s16 playNoteAsLoud(Ptr<Bank> bank, s32 number, s32 voice, u8 left, u8 right);
s16 wayToTurn(s16 from, s16 to);
s16 thirdOfStock(s16 which);
void startPiece(u32 piece);
void stopPiece(u32 piece);
void drawOptions(u32 scene, u32 hasRumble);
void setColours(u32 thing, u32 first, u32 second);
void startPlay(u32 scene, s16 isNew);
void startPart(u32 scene);
void loadLetters();
void enterRoom(u32 scene);
void startTaskOnce();
void startRoom(u32 scene);
void loadActors();
void relight(Ptr<u8> object);
void poseActors();
void startPrepared(Ptr<Scene> scene, u32 a1, u32 a2, u32 leftover);
void runRoom(u32 scene);
void linkMaskedPrimitives(u32 place);
s32 isUnderThree(s32 number);
void showMovie(u32 scene, s32 number, s16 isDark, s16 after);
void setBitOf(u32 bits, s16 number, s16 copy);
s32 findChoice(s32 number);
s32 setHint(u32 value, u32 other);
void raisePower(u32 scene, u32, s16 time);
void preparePicture();
s32 showPicture(s32 depth);
void leaveScene(u32 scene, s16 stays);
void setMode(s16 mode);
s32 attach(u32 actor, u32 what, s16 once);
void pointOfBody(Ptr<Actor> actor, u32 which, Ptr<u16> out);
u32 replaceBanks(u32 notes, s16 kind);
s32 playOutSlowly(u32 actor, s16 number);
void setCamera();
void resetItemMenu();
s32 testBitOf(Ptr<u32> bits, s16 number, s16 copy);
s32 showFoundThing(u32 scene, s32 which, u32 text, s16 how, u32 things, u32 place);
void setOwnHandler(Ptr<s16> actor, u32 handler);
void defaultHandler(Ptr<Actor> actor);
s32 kindToNumber(s16 kind);
void clearFour();
void clearActors();
void prepareShades();
void resetPanels();
void loadMenuPictures();
void startSound();
void closeBanks();
void loadTexts(Ptr<u32> part);
void setUpPicture();
u32 loadZone(u32 scene, s16 zone);
void drawPicture();
s32 loadAnimations(u32 owner, u32 to, s16 id);
void holdZone(Ptr<u8> object, s16 zone);
void placeAt(Ptr<Actor> actor, s32 x, s32 z);
u32 loadModelFile(u32 to, u32 number);
s32 loadItem(u32 parts, u32 file, s16 count, s16 x, s16 y, u32 palette, u32 blended);
u32 loadPictureFile();
void releaseZone(u32, s16 zone);
void setView(Ptr<Scene> scene);
s32 popPicture();
void drawItem(u32 parts, s16 count, s16 angle, s32 percent);
void loadActorsSounds(Ptr<Actor> actor);
void loadPlayersSounds(u32 scene, s16 isGiven, s16 number, u32 notes);
void loadPieces(u32, u32 b, u32 c, u32 d);
void setNextRoom(s16 room);
void setNextPart(s16 part);
void setNextPlace(s16 place);
void leavePicture(u32 scene, s16 comesBack);
void leaveKeypad(u32 scene, s16 comesBack);
void stopSound(u32 sounds, s16 number, s16 voice);
s32 shareSounds(Ptr<Actor> actor);
u32 addBanks(u32, u32 number, u32 notes);
s32 playMovie(s32 number, u16 drawsToo);
void setStock(Ptr<s16> values);
void setSecondStock(Ptr<s16> values);
void clearBlocks();
s32 loadActorsModel(u32 actor, u32 to);
void setUpModel(u32 actor, s16 place, u32 file);
void numberRecords();
void resetEffects();
void clearSounds();
void setRecord(Ptr<s16> number, u32 value, Ptr<u32> words);
void resetNumbers();
void resetFight(u32 scene);
void clearEntries();
void clearProgress();
void resetActor(u32 actor);
void loadSlot(s16 slot, s16 number);
void resetEvent(u32 scene);
void setLimit(Ptr<Scene> scene, u32 a, u32 b);
s16 stockOf(s16 number);
void silence();
s32 loadPlayersAnimations(u32 to);
s32 addBlock(u32 owner, u32 block, s16 index, s16 count);
s32 loadActorsAnimations(u32 actor, u32 to);
void releaseSequence(u32 sequence, u32 b, u32 c, u32 d);
u32 createSequence(u32 data, u32 places);
s32 showZone(u32 scene, s16 zone, s16 isLoaded);
u32 currentZoneData(Ptr<Scene> scene);
void loadShadows(u32 to);
s32 playOut(u32 actor, s16 number);
void setStep(Ptr<Player> player, s32 index);
void queueDimming(u32 entry);
void fadeColours(u32 thing, u32, u32, u32 leftover);
s32 addShadePicture(u32 shade);
void setHitSource(u32 a, u16 b);
void setSkeleton(u32 actor, Ptr<s16> offsets);
void prepareShadows();
u32 next32(u32 reader);
s32 loadBanks(u32 file, u32 notes, s16 kind, u32 banks, u32 memory);
void releaseBlock(u32 block, u32 b, u32 c, u32 d);
u32 loadAnyhow(u32 archive, u32 number, u32 to);
void loadIntoSlot(s16 slot, s16 number);
void buildPlayer(u32 model, u32 data);
void readSequence(u32 reader, u32 sequence);
void prepareMap(u32 scene, s32 number);
s16 pickUp(u32 scene, u32 number, u32, u32 leftover);
u32 loadFile(u32 archive, u32 number, u32 to);
u32 loadMeanwhile(u32 archive, u32 number, u32 to);
s32 claimEntry(u32 owner, s16 id, s16 shared);
void dropStreams();
s32 hasMusicOpen(u32 banks, s16 which);
void endMusic(u32 banks, s16 which);
void placeFigureParts(u32, Ptr<s16> places, s16 count);
s32 loadOwn54(u32 owner, u32 to);
void uploadPalettes(u32 pack, u16 x, u16 y);
s32 buildFigure(u32 actor, u32 data, s16 count);
void resetPanelsToo();
void prepareStreams();
void prepareFade();
void forgetSlots();
void resetFade();
void flushQueue();
void resetRumble();
void prepareText();
void makeYesNo(u32 box, u32, u32 c, u32 d);
void readPalettes(u32 reader);
void readPaletteNumbers(u32 reader);
void readSteps(u32 reader);
void readPieces(u32 reader);
void readColours(u32 reader);
void readPlaces(u32 reader);
s32 findFound(s32 number);
s32 findTaken(s32 number);
s32 addToList(u32 scene, s16 number, s16 really);
s32 leavePlay(u32, u32, u32, u32 leftover);
void freeActors();
void tickPlayTime();
void showFrame();
void startFrame(u32 colour);
void sendLevels();
void playPattern();
void decodeFrame24();
s32 startMovie(s32 frames);
s32 endMovie();
s32 placeMovie(s16 x, s16 y);
s32 openMovie(u32 name, u32 stream, u32 buffer);
void startFade(s16 target, s16 steps, u16 what);
void setAllStock(s16 value);
void stopAll();
void freeBanks();
void setSounds(s16 row);
u32 loadLastBank(u32 notes, s16 kind, u32 bank);
void keepHealth(u32 scene);
void setDiscVolume(u8 left, u8 right);
s32 progressStage();
void aim(Ptr<Actor> actor);
s32 tryEvent(u32, u32, u32, u32 leftover);
s32 turnToActor(Ptr<Actor> actor, s16 divisor, s16 other);
s32 useAtPlace(u32 actor);
s32 readyPower(u32 scene, u32 actor, u32, u32 leftover);
s32 chargePower(u32 scene, u32 actor, u32, u32 leftover);
s32 firePower(u32 scene, u32 actor, u32, u32 leftover);
s32 followPower(u32 scene, u32 actor, u32, u32 leftover);
s32 putAwayPower(u32, u32 actor);
s32 finishPower(u32, u32 actor, u32, u32 leftover);
s32 swing(u32 actor, u32, u32, u32 leftover);
s32 strike(u32 actor, u32, u32, u32 leftover);
s32 recover(u32 actor, u32, u32, u32 leftover);
s32 stagger(u32 actor, u32, u32, u32 leftover);
void suffer(u32 actor, u32, u32, u32 leftover);
void lieStunned(u32 actor, u32, u32, u32 leftover);
void leaveState(Ptr<Actor> actor);
void takeDrug(u32 scene, u32 actor);
void spend(u32 actor, s32 amount);
s16 stopVoice0();
s32 bendVoice0(u32, s16 note, s16 amount);
s32 playVoice0(u32, s16 note);
void chargeUp(u32 actor, s16 rate);
void chargeFeedback(Ptr<Actor> actor);
void playHitSound(u32, Ptr<Actor> actor);
void struggle(Ptr<Actor> actor);
// jumpBack, 801476f4h.
void jumpInHistory(s16 count);
// What five of the six functions for the use of power (8013dcfch to 8013e604h) begin with: whether the player was hit, and what goes with it. The charge is lost.
bool losesPower(u32 actor, u32 leftover);
// The drug in use, the word at +66ch of the scene, as they read it.
inline s16 drugInUse(u32 scene) { return read<u16>(scene + 0x66c); }
s16 damageTaken(Ptr<Actor> actor, s16 reaction);
s32 react(u32 actor, s16 unknown, s16 amount, u32 leftover);
// takeHit (801404b4h), with what its caller has in $s0 and $a3.
s32 takeHitWith(u32 actor, u32 s0, u32 a3);
s16 findPicture(u32 scene, s32 number);
void closeGap(u32 scene, s16 from);
s32 reactToPower(u32 actor, u32, s16 amount, u32 leftover);
s32 reactToShot(u32 actor, u32, s16 amount, u32 leftover);
void reactToLimb(u32 actor, u32, s16 amount, u32 leftover);
void hurtPlayer(u32 player, u32, s16 amount, s16 which);
s32 goSecond(u32 actor);
s32 goThird(u32 actor, s16 variant);
s32 goFourth(u32 actor);
void readButtons(Ptr<History> history, Ptr<Actor> actor);
void measureActors();
void drawStatus(s32 charge, s32 hidden, s32 flickers, s32 dimmed);
void drawMap(u32 scene);
s32 updateMenu(Ptr<Scene> scene, u32, u32, u32 leftover);
void runHandler(Ptr<Scene> scene, Ptr<Actor> actor);
void runThing(Ptr<Scene> scene, Ptr<Thing> thing);
void drawShadow(u32 actor);
void showThing(u32, u32 thing);
s16 pickZone(Ptr<u8> object, s32 x, s32 y);
// resolveHits (801486a4h). What it gives testHits last, which goes on in $a3, is put in the argument, if it gives it anything.
void resolveHitsOfAll(u32& a3);
// What goSecond (80143a44h), goThird (80143b58h) and goFourth (801438c4h) share.
s32 goWith(u32 actor, u16 number, u16 turn, u16 ended = 2);
void layOutActor(u32 actor);
void showActor(u32 actor);
s32 isInTrigger(u32 thing);
void stopAtWalls(Ptr<Actor> actor);
s16 playNoteOf(Ptr<Bank> banks, s16 which, u8 tone, u8 program, u8 key, u8 volume, s32 voice);
void startPatternNumber(s16 number);
void startEffect(u32 what);
void die(Ptr<Actor> actor, u32, u32, u32 leftover);
void hurtAndTurn(Ptr<Actor> actor, s16 amount, s16 always, u32 leftover);
void mirrorPoint(s32 x, s32 y, Ptr<s32> outX, Ptr<s32> outY);
s32 checkEvents(Ptr<Scene> scene, u32 cause);

s32 fillTableEntry(u32 end, u32 e, u32 a, u32 b, s16 index);

}  // namespace game
