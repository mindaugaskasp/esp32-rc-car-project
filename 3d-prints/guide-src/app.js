// The assembly guide's 3D picture and everything the page does: plain WebGL, no library.
// It runs once the page is read, on the drawings that build.py put into the element "guide-data".
//
// Two guides use it: the car's (car_guide.py) and the remote's (remote_guide.py). Without a suspension (sus) nothing moves.
//
// The drawings' keys are short, because there are thousands of them:
//   mesh      lo, hi: opposite corners of its box, in mm · s: mm per stored number
//             p: the corners of its triangles · m: their normals · l: the ends of its edge lines (all base64)
//             n, k: how many corners and line ends
//   piece     m: mesh · c: color · t: place · r: rotation as three rows (none: as stored) · g: drawn faint
//             pane: drawn as a tinted pane
//             lab: label · ex: where it is pulled to while a step shows its pieces apart
//             sw: [point, axis, degrees] it swings in on
//             steps: the steps of its chapter that show it · tk: its tracks in a step that plays a procedure
//   on the car, a piece also has
//             sec: the number of the chapter that fits it · id: the chapter whose label it carries
//             sg: it stays faint in See through
//             mv: the group it moves with when the car steers or springs
//             sp: [point, axis, turns per turn of the motor] it spins on
//             on: for a screw or insert, the number of the piece it sits in · step: of its chapter, the step that fits it
//   hardware  typ: mesh · pos: places · dir: the way it points · frm, out: the way and how far it is pulled out
//             early: it goes into its part before the step's parts come together · into: how that part's name begins,
//             where another part lies closer
//             ways: such a way for each place, where they differ · hole: how far it first backs straight out of its hole
//             lab: label · first: only the first place is labeled · at: where the label points
//             mvs: the group each place moves with
//   step      t: title · d: lines · more: HTML under them · warn: warning · cam: [turn, height] in degrees · fit: {c, r}, the ball to frame
//             hw: hardware going in · old: hardware already in · rides: {keys, ex}: hardware already in a part that starts apart by ex · marks: [words, point, {good, on}]: good tells how a test turned out, on when the label shows · at: where it is drawn
//             around: the numbers of the pieces around it, counted through car and then drive
//             kept: screws and inserts from earlier steps, each as a piece that goes where its part goes
//             play: the procedure it plays, with its length (len), captions (caps) and, if it has one, a reading (read)
//   paint     where the printed parts can be painted: parts: id, name, meshes · designs: name, looks by part id · palette: [name, color]
//             a look: [color, finish]
//   page      what a guide says of the thing it builds: finished, its last entry's name · tips: its lines there · framing: what the camera shows
//   tracks    a track is a list of [seconds, value]. A piece's tracks: a: degrees about ax, a [point, axis] · d: shift
//             on, hot: the spans of seconds in which the piece is drawn, and outlined
//             glow: how hot it looks, from 0 to 1

const guide = JSON.parse(document.getElementById('guide-data').textContent);

function byId(id) {
  return document.getElementById(id);
}

// ---- Numbers, vectors and rotations

const IDENTITY = [
  [1, 0, 0],
  [0, 1, 0],
  [0, 0, 1],
];
const AXES = [0, 1, 2];

function clamp(value, low, high) {
  return Math.max(low, Math.min(high, value));
}

function smoothStep(share) {
  return share * share * (3 - 2 * share);
}

function add(a, b) {
  return [a[0] + b[0], a[1] + b[1], a[2] + b[2]];
}

function subtract(a, b) {
  return [a[0] - b[0], a[1] - b[1], a[2] - b[2]];
}

function addScaled(a, b, scale) {
  return [a[0] + b[0] * scale, a[1] + b[1] * scale, a[2] + b[2] * scale];
}

function dot(a, b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

function cross(a, b) {
  return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
}

// A piece without a rotation is drawn as its mesh is stored.
function rotate(rotation, vector) {
  if (!rotation) return vector;
  return [dot(rotation[0], vector), dot(rotation[1], vector), dot(rotation[2], vector)];
}

function multiply(a, b) {
  const entry = (row, column) => a[row][0] * b[0][column] + a[row][1] * b[1][column] + a[row][2] * b[2][column];
  return AXES.map((row) => AXES.map((column) => entry(row, column)));
}

function transposed(rotation) {
  return AXES.map((row) => AXES.map((column) => rotation[column][row]));
}

function rotationAbout(axis, radians) {
  const cos = Math.cos(radians);
  const sin = Math.sin(radians);
  const rest = 1 - cos;
  const [x, y, z] = axis;
  return [
    [cos + x * x * rest, x * y * rest - z * sin, x * z * rest + y * sin],
    [y * x * rest + z * sin, cos + y * y * rest, y * z * rest - x * sin],
    [z * x * rest - y * sin, z * y * rest + x * sin, cos + z * z * rest],
  ];
}

function turnedAbout(place, point, turn) {
  return {
    t: add(rotate(turn, subtract(place.t, point)), point),
    r: multiply(turn, place.r || IDENTITY),
  };
}

function radians(degrees) {
  return (degrees * Math.PI) / 180;
}

function boxMiddle(mesh) {
  return AXES.map((axis) => (mesh.lo[axis] + mesh.hi[axis]) / 2);
}

function colorOf(hex) {
  return [1, 3, 5].map((start) => parseInt(hex.substr(start, 2), 16) / 255);
}

function bytesOf(base64) {
  const text = atob(base64);
  const bytes = new Uint8Array(text.length);
  for (let i = 0; i < text.length; i++) bytes[i] = text.charCodeAt(i);
  return bytes.buffer;
}

// Hardware is stored pointing up. The six plain directions have their rotation written out;
// any other is worked out once.
const rotationsFromUp = {
  '0,0,1': null,
  '0,0,-1': [
    [1, 0, 0],
    [0, -1, 0],
    [0, 0, -1],
  ],
  '1,0,0': [
    [0, 0, 1],
    [0, 1, 0],
    [-1, 0, 0],
  ],
  '-1,0,0': [
    [0, 0, -1],
    [0, 1, 0],
    [1, 0, 0],
  ],
  '0,1,0': [
    [1, 0, 0],
    [0, 0, 1],
    [0, -1, 0],
  ],
  '0,-1,0': [
    [1, 0, 0],
    [0, 0, -1],
    [0, 1, 0],
  ],
};

function rotationFromUp(direction) {
  const key = direction.join(',');
  if (!(key in rotationsFromUp)) {
    const alongY = Math.abs(direction[1]) >= 0.99;
    const side = alongY ? [1, 0, 0] : [direction[2], 0, -direction[0]];
    const length = Math.hypot(side[0], side[1], side[2]);
    const across = side.map((value) => value / length);
    const along = cross(direction, across);
    rotationsFromUp[key] = AXES.map((row) => [across[row], along[row], direction[row]]);
  }
  return rotationsFromUp[key];
}

// ---- WebGL: one program draws every piece, a second one the outline round chosen pieces

const PIECE_VERTEX_SHADER = `
  attribute vec3 corner;
  attribute vec3 normal;
  uniform vec3 boxLow, shift;
  uniform float mmPerStep;
  uniform mat3 rotation;
  uniform mat4 viewProjection;
  varying vec3 turnedNormal, onPart;
  void main() {
    onPart = boxLow + corner * mmPerStep;
    vec3 placed = rotation * onPart + shift;
    turnedNormal = rotation * normal;
    gl_Position = viewProjection * vec4(placed, 1.);
  }`;

// finish: 0 plain, 1 matte filament, 2 filament with glitter. Both filaments show the print's layers from close by.
// Glitter: the part is cut into small cubes, each with a flake tilted its own way, which flashes when it mirrors the light.
// From far away the cubes grow with the pixels, or the flakes would flicker.
const PIECE_FRAGMENT_SHADER = `
  #ifdef GL_FRAGMENT_PRECISION_HIGH
  precision highp float;
  #else
  precision mediump float;
  #endif
  varying vec3 turnedNormal, onPart;
  uniform vec4 color;
  uniform vec3 eye;
  uniform float upright;
  uniform float unlit, finish, mmPerPixel;
  const float LAYER_MM = .2, FLAKE_MM = .3;
  float chance(vec3 cube) {
    return fract(sin(dot(cube, vec3(12.9898, 78.233, 37.719))) * 43758.5453);
  }
  void main() {
    vec3 normal = normalize(turnedNormal);
    vec3 toLight = normalize(eye + vec3(.35, .25, .9 * upright));
    float keyLight = max(dot(normal, toLight), 0.);
    float fillLight = max(dot(normal, normalize(eye + vec3(-.8, .3, -.2))), 0.);
    float light = mix(.42 + .5 * keyLight + .18 * fillLight, 1., unlit);
    vec3 flash = vec3(0.);
    if (finish > .5 && unlit < .5) {
      float layersSeen = clamp(LAYER_MM / mmPerPixel / 3. - .4, 0., 1.) * (1. - abs(normal.z));
      light *= 1. - .12 * layersSeen * (.5 + .5 * cos(onPart.z * 6.2832 / LAYER_MM));
      if (finish > 1.5) {
        vec3 halfway = normalize(eye + toLight);
        float cubeMm = max(FLAKE_MM, exp2(ceil(log2(mmPerPixel * .8))));
        vec3 inCubes = onPart / cubeMm + .013;
        vec3 cube = floor(inCubes);
        vec3 fromMiddle = inCubes - cube - .5;
        float flake = 1. - smoothstep(.3, .5, length(fromMiddle - normal * dot(fromMiddle, normal)));
        vec3 tilt = vec3(chance(cube), chance(cube + 17.), chance(cube + 41.)) - .5;
        float glint = pow(max(dot(normalize(normal + tilt * 1.2), halfway), 0.), 70.);
        float sheen = pow(max(dot(normal, halfway), 0.), 6.);
        light *= .86;
        flash = mix(color.rgb, vec3(1.), .55) * (glint * flake + sheen * .12);
      }
    }
    gl_FragColor = vec4((color.rgb * light + flash) * color.a, color.a);
  }`;

const OUTLINE_VERTEX_SHADER = `
  attribute vec2 corner;
  varying vec2 uv;
  void main() {
    uv = corner * .5 + .5;
    gl_Position = vec4(corner, 0., 1.);
  }`;

// The chosen pieces are drawn into a mask. Every point near the mask but not on it gets the ink, with a thin white rim.
const OUTLINE_FRAGMENT_SHADER = `
  precision mediump float;
  uniform sampler2D mask;
  uniform vec2 pixel;
  uniform vec3 ink;
  varying vec2 uv;
  void main() {
    float own = texture2D(mask, uv).a, ring = 0., rim = 0.;
    for (int i = 0; i < 12; i++) {
      float angle = float(i) * .5235988;
      vec2 outward = vec2(cos(angle), sin(angle)) * pixel;
      ring = max(ring, max(texture2D(mask, uv + outward * 3.).a, texture2D(mask, uv + outward * 1.5).a));
      rim = max(rim, texture2D(mask, uv + outward * 4.5).a);
    }
    ring *= 1. - own;
    rim = max(rim * (1. - own) - ring, 0.) * .85;
    gl_FragColor = vec4(ink * ring + vec3(rim), ring + rim);
  }`;

const PIECE_UNIFORMS = ['boxLow', 'shift', 'mmPerStep', 'rotation', 'viewProjection', 'color', 'eye', 'unlit', 'finish', 'mmPerPixel', 'upright'];
const FINISH_NUMBER = { matte: 1, sparkle: 2 };
const OUTLINE_INK = [0.561, 0.298, 0.22];
const EDGE_LINE_SHADE = 0.35;
const GHOST_EDGE_COLOR = [0.3, 0.35, 0.4, 0.1];
const MAX_PIXEL_RATIO = 2;
const FULL_VIEW_CORNERS = [-1, -1, 1, -1, -1, 1, 1, 1];

const pictureCanvas = byId('picture');
const gl = pictureCanvas.getContext('webgl', { alpha: true, antialias: true, premultipliedAlpha: true });
const pieceShader = { program: null };
let outlinePass = null;
let meshBuffers = {};

function compiledShader(type, source) {
  const shader = gl.createShader(type);
  gl.shaderSource(shader, source);
  gl.compileShader(shader);
  if (!gl.getShaderParameter(shader, gl.COMPILE_STATUS)) throw gl.getShaderInfoLog(shader);
  return shader;
}

function linkedProgram(vertexSource, fragmentSource) {
  const program = gl.createProgram();
  gl.attachShader(program, compiledShader(gl.VERTEX_SHADER, vertexSource));
  gl.attachShader(program, compiledShader(gl.FRAGMENT_SHADER, fragmentSource));
  gl.bindAttribLocation(program, 0, 'corner');
  gl.linkProgram(program);
  return program;
}

function startOutlinePass() {
  const program = linkedProgram(OUTLINE_VERTEX_SHADER, OUTLINE_FRAGMENT_SHADER);
  const corners = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, corners);
  gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(FULL_VIEW_CORNERS), gl.STATIC_DRAW);
  outlinePass = {
    program,
    corners,
    mask: null,
    pixel: gl.getUniformLocation(program, 'pixel'),
    ink: gl.getUniformLocation(program, 'ink'),
  };
}

function startPieceShader() {
  const program = linkedProgram(PIECE_VERTEX_SHADER, PIECE_FRAGMENT_SHADER);
  gl.useProgram(program);
  pieceShader.program = program;
  PIECE_UNIFORMS.forEach((name) => {
    pieceShader[name] = gl.getUniformLocation(program, name);
  });
  pieceShader.corner = gl.getAttribLocation(program, 'corner');
  pieceShader.normal = gl.getAttribLocation(program, 'normal');
  gl.enableVertexAttribArray(pieceShader.corner);
}

// Also run again after the browser has taken the WebGL context away and given it back: every buffer is then gone.
function startWebGL() {
  startOutlinePass();
  startPieceShader();
  meshBuffers = {};
}

function buffersOf(meshName) {
  if (meshBuffers[meshName]) return meshBuffers[meshName];
  const mesh = guide.mesh[meshName];
  const buffers = { cornerCount: mesh.n, lineEndCount: mesh.k };
  [
    ['corners', mesh.p],
    ['normals', mesh.m],
    ['lineEnds', mesh.l],
  ].forEach(([name, base64]) => {
    buffers[name] = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, buffers[name]);
    gl.bufferData(gl.ARRAY_BUFFER, bytesOf(base64), gl.STATIC_DRAW);
  });
  meshBuffers[meshName] = buffers;
  return buffers;
}

function columnsOf(rotation) {
  const rows = rotation || IDENTITY;
  return [rows[0][0], rows[1][0], rows[2][0], rows[0][1], rows[1][1], rows[2][1], rows[0][2], rows[1][2], rows[2][2]];
}

function drawFaces(buffers, color, opacity) {
  gl.uniform1f(pieceShader.unlit, 0);
  gl.uniform4f(pieceShader.color, color[0], color[1], color[2], opacity);
  gl.enableVertexAttribArray(pieceShader.normal);
  gl.bindBuffer(gl.ARRAY_BUFFER, buffers.corners);
  gl.vertexAttribPointer(pieceShader.corner, 3, gl.UNSIGNED_SHORT, false, 0, 0);
  gl.bindBuffer(gl.ARRAY_BUFFER, buffers.normals);
  gl.vertexAttribPointer(pieceShader.normal, 3, gl.BYTE, true, 0, 0);
  // the faces stand a little back, so the edge lines drawn on them are not half hidden
  gl.enable(gl.POLYGON_OFFSET_FILL);
  gl.polygonOffset(1, 1);
  gl.drawArrays(gl.TRIANGLES, 0, buffers.cornerCount);
  gl.disable(gl.POLYGON_OFFSET_FILL);
}

function drawEdgeLines(buffers, color) {
  gl.uniform1f(pieceShader.unlit, 1);
  gl.disableVertexAttribArray(pieceShader.normal);
  gl.vertexAttrib3f(pieceShader.normal, 0, 0, 1);
  gl.uniform4f(pieceShader.color, color[0], color[1], color[2], color[3]);
  gl.bindBuffer(gl.ARRAY_BUFFER, buffers.lineEnds);
  gl.vertexAttribPointer(pieceShader.corner, 3, gl.UNSIGNED_SHORT, false, 0, 0);
  gl.drawArrays(gl.LINES, 0, buffers.lineEndCount);
}

// place: {t, r}. look: {ghost: true} for the pale lines of a faint piece, {opacity} for lines stronger than the faces,
// {finish} for a painted part.
function drawMesh(meshName, color, opacity, place, look = {}) {
  const mesh = guide.mesh[meshName];
  const buffers = buffersOf(meshName);
  gl.uniform3fv(pieceShader.boxLow, mesh.lo);
  gl.uniform1f(pieceShader.mmPerStep, mesh.s);
  gl.uniform3fv(pieceShader.shift, place.t);
  gl.uniformMatrix3fv(pieceShader.rotation, false, columnsOf(place.r));
  gl.uniform1f(pieceShader.finish, FINISH_NUMBER[look.finish] || 0);
  drawFaces(buffers, color, opacity);
  const lineColor = look.ghost
    ? GHOST_EDGE_COLOR
    : [color[0] * EDGE_LINE_SHADE, color[1] * EDGE_LINE_SHADE, color[2] * EDGE_LINE_SHADE, look.opacity || opacity];
  drawEdgeLines(buffers, lineColor);
}

function beginPicture(widthPx, heightPx, lens) {
  if (pictureCanvas.width !== widthPx || pictureCanvas.height !== heightPx) {
    pictureCanvas.width = widthPx;
    pictureCanvas.height = heightPx;
  }
  gl.viewport(0, 0, widthPx, heightPx);
  gl.clearColor(0, 0, 0, 0);
  gl.clearDepth(1);
  gl.depthMask(true);
  gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
  gl.enable(gl.DEPTH_TEST);
  gl.depthFunc(gl.LEQUAL);
  gl.enable(gl.BLEND);
  gl.blendFunc(gl.ONE, gl.ONE_MINUS_SRC_ALPHA);
  gl.uniformMatrix4fv(pieceShader.viewProjection, false, lens.viewProjection);
  gl.uniform3fv(pieceShader.eye, lens.eye);
  gl.uniform1f(pieceShader.upright, lens.axes.up[2] < 0 ? -1 : 1);
  gl.uniform1f(pieceShader.mmPerPixel, lens.mmPerPixel);
}

function outlineMask(widthPx, heightPx) {
  let mask = outlinePass.mask;
  if (mask && mask.widthPx === widthPx && mask.heightPx === heightPx) return mask;
  if (mask) {
    gl.deleteTexture(mask.texture);
    gl.deleteFramebuffer(mask.frame);
  }
  mask = { widthPx, heightPx, texture: gl.createTexture(), frame: gl.createFramebuffer() };
  outlinePass.mask = mask;
  gl.bindTexture(gl.TEXTURE_2D, mask.texture);
  gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, widthPx, heightPx, 0, gl.RGBA, gl.UNSIGNED_BYTE, null);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
  gl.bindFramebuffer(gl.FRAMEBUFFER, mask.frame);
  gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, mask.texture, 0);
  return mask;
}

// The chosen pieces again, on top of everything in their own colors, with an outline round them all.
function drawOutlined(pieces, widthPx, heightPx, pixelRatio) {
  if (!pieces.length) return;
  const mask = outlineMask(widthPx, heightPx);
  gl.bindFramebuffer(gl.FRAMEBUFFER, mask.frame);
  gl.clear(gl.COLOR_BUFFER_BIT);
  gl.disable(gl.DEPTH_TEST);
  pieces.forEach((piece) => drawMesh(piece.mesh, [1, 1, 1], 1, piece));
  gl.bindFramebuffer(gl.FRAMEBUFFER, null);
  gl.enable(gl.DEPTH_TEST);
  gl.clear(gl.DEPTH_BUFFER_BIT);
  pieces.filter((piece) => !piece.setByViewer)
    .forEach((piece) => drawMesh(piece.mesh, colorOf(piece.color), 1, piece, { finish: piece.finish }));
  gl.useProgram(outlinePass.program);
  gl.disable(gl.DEPTH_TEST);
  gl.bindBuffer(gl.ARRAY_BUFFER, outlinePass.corners);
  gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0);
  gl.bindTexture(gl.TEXTURE_2D, mask.texture);
  gl.uniform2f(outlinePass.pixel, pixelRatio / widthPx, pixelRatio / heightPx);
  gl.uniform3fv(outlinePass.ink, OUTLINE_INK);
  gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
  gl.useProgram(pieceShader.program);
  gl.enable(gl.DEPTH_TEST);
}

// ---- The build as one timeline: a start, every step in order, and the finished car

const KEYBOARD_TIP = 'The arrow keys ← and → move the animation a few frames. Hold one down to skim. With Shift they go to the next or previous step.';

function timelineOf(drawings) {
  const tips = matchMedia('(hover: hover)').matches ? KEYBOARD_TIP : '';
  const entries = [{ kind: 'start', title: drawings.start[0], text: drawings.start[1], tips }];
  drawings.order.forEach((chapterId, chapterNumber) => {
    const chapter = drawings.scenes[chapterId];
    chapter.steps.forEach((step, stepNumber) => {
      entries.push({
        kind: 'step',
        chapterId,
        chapterNumber,
        chapter,
        stepNumber,
        step,
        title: step.t,
        text: step.d,
        more: step.more,
        warning: step.warn,
      });
    });
  });
  entries.push({
    kind: 'end',
    title: drawings.finished[0],
    text: drawings.finished[1],
    more: drawings.speed,
    tips: guide.page.tips,
  });
  return entries;
}

function firstEntryOfEachChapter(entries) {
  const first = {};
  entries.forEach((entry, index) => {
    if (entry.kind === 'step' && first[entry.chapterId] === undefined) first[entry.chapterId] = index;
  });
  return first;
}

const timeline = timelineOf(guide);
const LAST = timeline.length - 1;
const isOptional = (entry) => entry.kind === 'step' && Boolean(entry.chapter.opt);
const OPTIONAL_STEP_COUNT = timeline.filter(isOptional).length;
// the chapters that the build needs come first
const STEP_COUNT = timeline.length - 2 - OPTIONAL_STEP_COUNT;
const firstEntryOf = firstEntryOfEachChapter(timeline);

// Time counts entries: its whole part is the entry shown, the rest is how far that step has come.
const STEP_BEGUN = 0.001;
const STEP_DONE = 0.97;
const STEP_SECONDS = 4.2;
const AFTER_EVERY_CHAPTER = 1e3;

const reducedMotion = matchMedia('(prefers-reduced-motion: reduce)').matches;

const playback = {
  time: 0,
  goal: null, // the time it is running to after a step was chosen
  goalSpeed: 0,
  playing: false,
  stopAt: null, // where playing ends. None: at the finished car
};

// What the picture shows now. Filled in when an entry is entered and when a frame is drawn.
const shown = {
  index: -1,
  parts: [],
  hardware: [],
  earlierHardware: [],
  ridingHardware: null,
  partsFirst: false, // the step moves parts and hardware, one after the other
  hardwareApart: 0, // 1: pulled out, 0: in
  earlyApart: 0, // the same for hardware that goes in before the parts come together
  carried: new Map(), // for each piece of hardware going in, how far its part starts from its place
  restOfCar: [],
  kept: [],
  origin: [0, 0, 0], // where the chapter's own axes sit
  carMoves: false,
  seconds: 0, // how far a played procedure has come
  lens: null,
  pieces: null,
};

let restOfCar = 'ghost'; // or 'hide', or 'solid'

function entryAt(time) {
  return timeline[clamp(Math.floor(time), 0, LAST)];
}

function isStep(entry) {
  return entry.kind === 'step';
}

function originOf(entry) {
  return entry.step.at || entry.chapter.at;
}

function partsOfEntry(index) {
  const entry = timeline[index];
  if (!isStep(entry)) return [];
  return entry.chapter.parts.filter((part) => !part.steps || part.steps.indexOf(entry.stepNumber) >= 0);
}

function hardwareOfEntry(index) {
  const entry = timeline[index];
  if (!isStep(entry)) return [];
  const { hw = [], inPlay = [] } = entry.step; // inPlay: what the step's procedure itself shows going in
  return hw.filter((key) => !inPlay.includes(key)).map((key) => guide.hw[key]);
}

function chapterNumberAt(entry) {
  if (isStep(entry)) return entry.chapterNumber;
  return entry.kind === 'end' ? AFTER_EVERY_CHAPTER : -1;
}

// The start shows the car that the guide builds, as the end does.
function showsWholeCar(entry) {
  return !isStep(entry);
}

const pieceOfBuild = (number) => guide.car[number] || guide.drive[number - guide.car.length];

// The pieces of the car that earlier chapters have fitted, without those the step draws itself.
function restOfCarAt(index) {
  const entry = timeline[index];
  if (showsWholeCar(entry)) return [...guide.car, ...guide.onCar];
  const around = new Set(entry.step.around.map((number) => pieceOfBuild(number)));
  const isFittedBefore = ({ sec, step }) => sec < entry.chapterNumber || (sec === entry.chapterNumber && step < entry.stepNumber);
  const screws = guide.onCar.filter((screw) => isFittedBefore(screw) && around.has(guide.car[screw.on]));
  return [...around, ...screws];
}

// 1: pulled apart, 0: fitted. A step starts apart, comes together and then rests.
function pulledApart(stepShare) {
  const APART_UNTIL = 0.3;
  const COMING_TOGETHER = 0.5;
  return 1 - smoothStep(clamp((stepShare - APART_UNTIL) / COMING_TOGETHER, 0, 1));
}

// A step that moves parts and hardware does one after the other: early hardware goes into its part, the parts come
// together, the other hardware goes in. On the way it hangs beside the part it belongs to.
const TURNS_WITHOUT_EARLY = { early: null, parts: [0.1, 0.44], hardware: [0.48, 0.84] };
const TURNS_WITH_EARLY = { early: [0.06, 0.28], parts: [0.32, 0.56], hardware: [0.6, 0.86] };

function sharesApart(stepShare) {
  const together = pulledApart(stepShare);
  if (!shown.partsFirst) return { early: together, parts: together, hardware: together };
  const turns = shown.hardware.some((hardware) => hardware.early) ? TURNS_WITH_EARLY : TURNS_WITHOUT_EARLY;
  const shareIn = (turn) => (turn ? 1 - smoothStep(clamp((stepShare - turn[0]) / (turn[1] - turn[0]), 0, 1)) : 0);
  return { early: shareIn(turns.early), parts: shareIn(turns.parts), hardware: shareIn(turns.hardware) };
}

const wayOutOf = (hardware, placeNumber) => (hardware.ways ? hardware.ways[placeNumber] : hardware.frm);
const shareApartOf = (hardware) => (hardware.early ? shown.earlyApart : shown.hardwareApart);

function pulledOut(hardware, placeNumber, share) {
  const way = wayOutOf(hardware, placeNumber);
  if (!hardware.hole) return way.map((part) => part * hardware.out * share);
  const IN_THE_HOLE = 0.4;
  const headSide = hardware.typ.startsWith('w_') ? 1 : -1; // a washer points at the head, the others away from it
  const backedOut = headSide * Math.min(1, share / IN_THE_HOLE) * hardware.hole;
  const aside = Math.max(0, (share - IN_THE_HOLE) / (1 - IN_THE_HOLE)) * hardware.out;
  return way.map((part, axis) => part * aside + hardware.dir[axis] * backedOut);
}

// Where a piece of hardware is now. apart: how far the step's parts still are from their places.
function placeOfHardware(hardware, placeNumber, apart, share = shareApartOf(hardware)) {
  const carried = shown.carried.get(hardware)[placeNumber];
  const home = add(addScaled(hardware.pos[placeNumber], carried, apart), shown.origin);
  return add(home, pulledOut(hardware, placeNumber, share));
}

const isTool = (piece) => piece.m.startsWith('x_') || Boolean(piece.tool);
const startsApart = (piece) => Boolean(piece.sw) || piece.ex.some(Boolean);

// How far the part that a piece of hardware goes into starts from its place. Hardware that comes from another side
// than its part waits at its hole instead.
function shiftOfItsPart(hardware, placeNumber, movingParts) {
  const position = hardware.pos[placeNumber];
  const NEAR_MM = 3;
  const middle = addScaled(position, hardware.dir, guide.len[hardware.typ] / 2);
  const candidates = movingParts.filter((part) => !hardware.into || part.m.startsWith(hardware.into));
  const holding = candidates.map((part) => ({ part, box: boxAround(boxCorners(part)) })).filter(({ box }) => (
    [position, middle].some((point) => AXES.every((axis) => (
      point[axis] > box.low[axis] - NEAR_MM && point[axis] < box.high[axis] + NEAR_MM)))));
  const sizeOf = ({ box }) => AXES.reduce((size, axis) => size * (box.high[axis] - box.low[axis]), 1);
  holding.sort((a, b) => sizeOf(a) - sizeOf(b));
  if (!holding.length) return [0, 0, 0];
  const { ex } = holding[0].part;
  return hardware.early || dot(ex, wayOutOf(hardware, placeNumber)) > 0 ? ex : [0, 0, 0];
}

function hangHardwareOnParts() {
  const movingParts = shown.parts.filter((part) => startsApart(part) && !isTool(part));
  shown.partsFirst = movingParts.length > 0 && shown.hardware.length > 0;
  shown.carried = new Map(shown.hardware.map((hardware) => (
    [hardware, hardware.pos.map((_, i) => shiftOfItsPart(hardware, i, movingParts))])));
}

// Where a piece of a step is drawn while the step's pieces are this far apart.
function placeInStep(piece, apart, origin) {
  const share = isTool(piece) ? shown.hardwareApart : apart;
  let place = { t: addScaled(piece.t, piece.ex, share), r: piece.r };
  if (piece.on) {
    const [key, placeNumber] = piece.on;
    place.t = add(place.t, pulledOut(guide.hw[key], placeNumber, shown.hardwareApart));
  }
  if (piece.sw && apart) {
    const [point, axis, degrees] = piece.sw;
    place = turnedAbout(place, point, rotationAbout(axis, radians(degrees * apart)));
  }
  return { t: add(place.t, origin), r: place.r };
}

// ---- The car that moves: steering, suspension travel and turning wheels

const MAX_STEER_DEGREES = 20;
const SPIN_RADIANS_PER_SECOND = 7;
const STEERING_RETURNS_DEGREES_PER_SECOND = 60;
const SLIDER_SNAPS_TO_MIDDLE = 1.5; // degrees or mm
const TIRE_MESH = 'dr_tire';
const TIRE_MIDDLE = [15, 0, 0];
const FRONT_HUB_GROUPS = 'h';
// The steering chapter draws its own wheels. The moving car has the drive train's wheels instead.
const STEERING_CHAPTER_WHEEL_MESH = 'sx_wheel';

const car = {
  steerDegrees: 0,
  steeringReturns: false, // a pulled wheel was let go, and the servo straightens the wheels
  travelMm: 0, // suspension travel, pressed in is positive
  motorTurn: 0, // radians the motor has turned
  spinning: false,
  seeThrough: false,
  bodyLift: 0,
};

function carCanMove(entry) {
  if (!guide.sus) return false;
  if (entry.kind === 'end') return true;
  return isStep(entry) && entry.chapterId === 'servo' && entry.stepNumber === entry.chapter.steps.length - 1;
}

// A table has an entry for each of some evenly spread values.
// Returns the two entries around a share of the way through it.
function entriesAround(table, share) {
  const position = share * (table.length - 1);
  const index = clamp(Math.floor(position), 0, table.length - 2);
  return { lower: table[index], upper: table[Math.min(table.length - 1, index + 1)], share: position - index };
}

function travelShare() {
  return (car.travelMm - guide.sus.lo) / (guide.sus.hi - guide.sus.lo);
}

function steerShare() {
  return (car.steerDegrees + MAX_STEER_DEGREES) / (2 * MAX_STEER_DEGREES);
}

// A pose in the tables is [rotation as nine numbers, shift].
function blendedPose(a, b, share) {
  return [0, 1].map((part) => a[part].map((value, i) => value + (b[part][i] - value) * share));
}

// A group's table has a row for each wheel travel and, in a row, a pose for each steering angle.
// A table with one row, or a row with one pose, does not depend on that.
function poseOfGroup(group) {
  const atSteer = (row) => {
    const poses = entriesAround(row, steerShare());
    return blendedPose(poses.lower, poses.upper, poses.share);
  };
  const rows = entriesAround(guide.move[group], travelShare());
  const [turn, shift] = blendedPose(atSteer(rows.lower), atSteer(rows.upper), rows.share);
  return { rotation: [turn.slice(0, 3), turn.slice(3, 6), turn.slice(6, 9)], shift };
}

// Where a piece sits on the moving car. place: where it is drawn at rest. origin: where the car's own axes sit.
function placeOnMovingCar(piece, place, origin) {
  let moved = place;
  if (piece.sp && car.motorTurn) {
    const [point, axis, turnsPerMotorTurn] = piece.sp;
    moved = turnedAbout(moved, point, rotationAbout(axis, car.motorTurn * turnsPerMotorTurn));
  }
  if (piece.mv && (car.steerDegrees || car.travelMm)) {
    const pose = poseOfGroup(piece.mv);
    moved = {
      t: add(add(rotate(pose.rotation, subtract(moved.t, origin)), pose.shift), origin),
      r: multiply(pose.rotation, moved.r || IDENTITY),
    };
  }
  return { t: moved.t, r: moved.r };
}

function tireMiddle(tire) {
  return add(tire.t, rotate(tire.r, TIRE_MIDDLE));
}

function movingTires() {
  return guide.drive.filter((piece) => piece.m === TIRE_MESH);
}

// The wheels stand on the road, so the car's body sinks and rises instead:
// how far the wheels' middles have moved against the body.
function bodyLiftNow() {
  if (!shown.carMoves || !car.travelMm) return 0;
  const origin = guide.ch;
  let sum = 0;
  let count = 0;
  movingTires().forEach((tire) => {
    if (!tire.mv) return;
    const middle = tireMiddle(tire);
    const pose = poseOfGroup(tire.mv);
    sum += dot(pose.rotation[2], subtract(middle, origin)) + pose.shift[2] + origin[2] - middle[2];
    count++;
  });
  return count ? sum / count : 0;
}

function shockChangeMm(perTravel) {
  const lengths = entriesAround(perTravel, travelShare());
  return lengths.lower + (lengths.upper - lengths.lower) * lengths.share;
}

function showTravelReading() {
  const millimeters = (value) => Math.abs(value).toFixed(1);
  const front = shockChangeMm(guide.sus.f);
  const rear = shockChangeMm(guide.sus.r);
  const body = `Body ${millimeters(bodyLiftNow())} mm ${car.travelMm > 0 ? 'lower' : 'higher'}`;
  const frontShocks = `shocks ${millimeters(front)} mm ${front < 0 ? 'shorter' : 'longer'} in front`;
  const rearShocks = `${millimeters(rear)} mm at the rear`;
  byId('travel-reading').textContent = car.travelMm ? `${body} · ${frontShocks}, ${rearShocks}` : '';
}

function setSpinning(on) {
  car.spinning = on;
  byId('spin').setAttribute('aria-pressed', on);
  byId('spin').textContent = on ? 'Stop' : 'Spin the wheels';
  if (on) wake();
}

function returnSteering(dt) {
  const step = STEERING_RETURNS_DEGREES_PER_SECOND * dt;
  car.steerDegrees = Math.sign(car.steerDegrees) * Math.max(0, Math.abs(car.steerDegrees) - step);
  car.steeringReturns = car.steerDegrees !== 0;
  byId('steer').value = car.steerDegrees;
}

function straightenCar() {
  if (!guide.sus) return;
  car.steeringReturns = false;
  car.steerDegrees = 0;
  car.travelMm = 0;
  byId('steer').value = 0;
  byId('suspension').value = 0;
  showTravelReading();
  setSpinning(false);
}

// ---- A step that plays a procedure: its pieces follow tracks over the step's own seconds

function procedureAt(time) {
  const entry = entryAt(time);
  return (isStep(entry) && entry.step.play) || null;
}

// even: at one speed between two points of the track, in place of starting and ending softly.
function valueAlong(track, seconds, even) {
  if (seconds <= track[0][0]) return track[0][1];
  for (let i = 1; i < track.length; i++) {
    if (seconds >= track[i][0]) continue;
    const [fromSeconds, from] = track[i - 1];
    const [toSeconds, to] = track[i];
    const evenShare = (seconds - fromSeconds) / (toSeconds - fromSeconds);
    const share = even ? evenShare : smoothStep(evenShare);
    if (typeof from === 'number') return from + (to - from) * share;
    return from.map((value, axis) => value + (to[axis] - value) * share);
  }
  return track[track.length - 1][1];
}

function insideAnySpan(spans, seconds) {
  return Boolean(spans) && spans.some(([from, to]) => seconds >= from && seconds < to);
}

function placeInProcedure(tracks, place, seconds, origin) {
  let played = place;
  if (tracks.a) {
    const [point, axis] = tracks.ax;
    played = turnedAbout(played, add(point, origin), rotationAbout(axis, radians(valueAlong(tracks.a, seconds, tracks.even))));
  }
  return { t: tracks.d ? add(played.t, valueAlong(tracks.d, seconds, tracks.even)) : played.t, r: played.r };
}

// ---- A crash of the finished car: the whole car follows a track, hits something, and parts come loose.
// Until the hit the car is drawn as it is. From then on it is pale, and the parts that give are colored by their rank.

const CRASH_RANK_COLORS = ['#3f7fd0', '#d8261c', '#ee7f1a', '#eab70c', '#a8927f']; // rank 0 only bends
const CRASH_BOUGHT_COLOR = '#8a35cf';
const CRASHED_CAR_OPACITY = 0.1;
const CRASHED_TIRE_OPACITY = 0.05; // the parts that give often stand behind a tire
const HIT_THING_OPACITY = 0.4; // so a post does not hide what it broke
const GROUND_MESH = 'cr_ground';
const CRASH_ARROW_MM = 95;
const CRASH_ARROW_SECONDS_BEFORE_HIT = 0.5;
const NO_TURN = { t: [0, 0, 0], r: null };

const crash = { scene: null, seconds: 0, playing: false };

function colorOfMark(mark) {
  return mark.bought ? CRASH_BOUGHT_COLOR : CRASH_RANK_COLORS[mark.rank];
}

function crashHasHit() {
  return crash.seconds >= crash.scene.hitAt;
}

function advanceCrash(dt) {
  if (!crash.scene) return;
  if (crash.playing) crash.seconds = Math.min(crash.scene.len, crash.seconds + dt);
  if (crash.seconds >= crash.scene.len) crash.playing = false;
  if (crash.scene.steer) car.steerDegrees = valueAlong(crash.scene.steer, crash.seconds);
}

// Where a place on the car is in the scene now. list and number name the piece it belongs to.
function placeInCrash(place, list, number) {
  let moved = place;
  crash.scene.loose.forEach((loose) => {
    if (loose[list].indexOf(number) >= 0) moved = placeInProcedure(loose.tk, moved, crash.seconds, NO_TURN.t);
  });
  return placeInProcedure(crash.scene.car, moved, crash.seconds, NO_TURN.t);
}

function crashedPiece(piece, list, number) {
  const scene = crash.scene;
  const place = placeInCrash(placeOnCar(piece), list, number);
  if (!crashHasHit()) return drawnPiece(piece, place, { solid: true });
  const mark = list === 'car' && scene.marks.find((each) => each.car.indexOf(number) >= 0);
  if (mark) return { ...drawnPiece(piece, place, { solid: true }), color: colorOfMark(mark) };
  const opacity = piece.m === TIRE_MESH ? CRASHED_TIRE_OPACITY : CRASHED_CAR_OPACITY;
  return drawnPiece(piece, place, { opacity, ghost: true });
}

function crashPieces() {
  const scene = crash.scene;
  const things = scene.things.map((thing) => {
    const look = crashHasHit() && thing.m !== GROUND_MESH ? { opacity: HIT_THING_OPACITY } : { solid: true };
    return drawnPiece(thing, thing, look);
  });
  const onCar = guide.car.map((piece, number) => crashedPiece(piece, 'car', number));
  const screws = guide.onCar.filter(({ on }) => scene.hide.indexOf(on) < 0).map((screw) => crashedPiece(screw, 'car', screw.on));
  const turning = guide.drive.map((piece, number) => crashedPiece(piece, 'drive', number));
  return [...things, ...onCar.filter((piece, number) => scene.hide.indexOf(number) < 0), ...screws, ...turning];
}

// ---- The pieces of one frame, in drawing order

const PANE_OPACITY = 0.6; // the bottom plate and hot glue are tinted panes: this much of them covers what lies behind
const PANE_EDGE_OPACITY = 0.95;
const FAINT_CAR_OPACITY = 0.065;
const FAINT_CAR_MARKED_OPACITY = 0.16;
const FAINT_DRIVE_TRAIN_OPACITY = 0.34;
const FAINT_PART_OPACITY = 0.22;

// look: solid, or its opacity with ghost (pale edge lines) or pane (the tinted bottom plate).
// home: where the piece belongs in the finished build. The pieces of one part share it.
function drawnPiece(piece, place, look, home = piece.t) {
  const [color, finish] = paintOn(piece.m) || [piece.c];
  return {
    mesh: piece.m,
    part: partKey(guide.drawn[piece.m] || piece.m, home),
    chapter: piece.sec,
    color,
    finish,
    t: place.t,
    r: place.r,
    solid: Boolean(look.solid),
    opacity: look.solid ? 1 : look.opacity,
    ghost: Boolean(look.ghost),
    pane: Boolean(look.pane),
    boughtRow: guide.drawn[piece.m],
    screw: piece.m in guide.names,
    outlined: Boolean(piece.tk) && insideAnySpan(piece.tk.hot, shown.seconds),
  };
}

function placeOnCar(piece) {
  return shown.carMoves ? placeOnMovingCar(piece, piece, guide.ch) : piece;
}

function lookOfCarPiece(piece) {
  const entry = timeline[shown.index];
  const everythingWhole = !isStep(entry) || restOfCar === 'solid';
  const faintOnesShown = restOfCar !== 'hide' || !isStep(entry);
  const seeThrough = shown.carMoves && car.seeThrough;
  const whole = seeThrough ? Boolean(piece.sp || (piece.mv && !piece.sg)) : everythingWhole;
  if (whole && piece.pane) return { opacity: PANE_OPACITY, pane: true };
  if (whole && !piece.g) return { solid: true };
  if (faintOnesShown) return { opacity: piece.g ? FAINT_CAR_MARKED_OPACITY : FAINT_CAR_OPACITY, ghost: true };
  return null;
}

function restOfCarPieces() {
  const pieces = [];
  shown.restOfCar.forEach((piece) => {
    if (shown.carMoves && guide.drive.includes(piece)) return; // driveTrainPieces draws them then
    const look = lookOfCarPiece(piece);
    if (look) pieces.push(drawnPiece(piece, placeOnCar(piece), look));
  });
  return pieces;
}

function driveTrainPieces() {
  if (!shown.carMoves && !showsWholeCar(timeline[shown.index])) return [];
  return guide.drive.map((piece) => {
    const look = piece.g ? { opacity: FAINT_DRIVE_TRAIN_OPACITY } : { solid: true };
    return drawnPiece(piece, placeOnCar(piece), look);
  });
}

// A faint part of a step shows where things go. It is left out when the rest of the car already draws the same mesh.
function placeOfStepPart(part, apart) {
  const origin = shown.origin;
  if (!part.g) {
    const place = placeInStep(part, apart, origin);
    return shown.carMoves ? placeOnMovingCar(part, place, origin) : place;
  }
  const alreadyDrawn = restOfCar !== 'hide' && shown.restOfCar.some((piece) => piece.m === part.m);
  if (alreadyDrawn) return null;
  return { t: add(addScaled(part.t, part.ex, apart), origin), r: part.r };
}

function lookOfStepPart(part) {
  if (part.g) return { opacity: FAINT_PART_OPACITY, ghost: true };
  return part.pane ? { opacity: PANE_OPACITY, pane: true } : { solid: true };
}

const GLOW_COLOR = '#ff5314';

// A color on its way to the glow of hot metal. heat: 0 is cold, 1 is hot.
function heated(color, heat) {
  const glow = colorOf(GLOW_COLOR);
  const mixed = colorOf(color).map((part, i) => part + (glow[i] - part) * heat);
  return `#${mixed.map((part) => Math.round(part * 255).toString(16).padStart(2, '0')).join('')}`;
}

function stepPieces(apart, parts = shown.parts) {
  const pieces = [];
  parts.forEach((part) => {
    const tracks = part.tk;
    if (shown.carMoves && part.m === STEERING_CHAPTER_WHEEL_MESH) return;
    if (tracks && tracks.on && !insideAnySpan(tracks.on, shown.seconds)) return;
    const place = placeOfStepPart(part, apart);
    if (!place) return;
    const played = tracks ? placeInProcedure(tracks, place, shown.seconds, shown.origin) : place;
    const piece = drawnPiece(part, played, lookOfStepPart(part), add(part.t, shown.origin));
    if (tracks && tracks.glow) piece.color = heated(piece.color, valueAlong(tracks.glow, shown.seconds));
    pieces.push(piece);
  });
  return pieces;
}

function screwPiece(hardware, place, home) {
  return {
    mesh: hardware.typ,
    part: partKey(hardware.typ, home),
    color: guide.col[hardware.typ],
    t: place.t,
    r: place.r,
    solid: true,
    opacity: 1,
    screw: true,
  };
}

function hardwarePieces(apart) {
  return shown.hardware.flatMap((hardware) => {
    const rotation = rotationFromUp(hardware.dir);
    return hardware.pos.map((position, i) => (
      screwPiece(hardware, { t: placeOfHardware(hardware, i, apart), r: rotation }, add(position, shown.origin))));
  });
}

function ridingHardwarePieces(apart) {
  if (!shown.ridingHardware) return [];
  const { keys, ex } = shown.ridingHardware;
  const from = addScaled(shown.origin, ex, apart);
  return keys.map((key) => guide.hw[key]).flatMap((hardware) => hardware.pos.map((position) => (
    screwPiece(hardware, { t: add(position, from), r: rotationFromUp(hardware.dir) }, add(position, shown.origin)))));
}

function earlierHardwarePieces() {
  return shown.earlierHardware.flatMap((hardware) => hardware.pos.map((position, i) => {
    const home = { t: add(position, shown.origin), r: rotationFromUp(hardware.dir) };
    if (!shown.carMoves) return screwPiece(hardware, home, home.t);
    const mover = hardware.mvs ? { mv: hardware.mvs[i] } : hardware;
    return screwPiece(hardware, placeOnMovingCar(mover, home, shown.origin), home.t);
  }));
}

function piecesToDraw(apart) {
  if (crash.scene) return crashPieces();
  return [
    ...restOfCarPieces(), ...driveTrainPieces(), ...stepPieces(apart), ...stepPieces(apart, shown.kept), ...hardwarePieces(apart),
    ...earlierHardwarePieces(), ...ridingHardwarePieces(apart),
  ].map(asTheViewerWants);
}

// ---- How see-through each part is, as the viewer set it by clicking the part

const HOME_GRID_MM = 0.5; // the same part stands at the same place in every step, to within this
const VIEWER_EDGE_OPACITY_MORE = 0.25;

const transparencyOf = {}; // by the part's key: 0 is solid, 1 is hidden. None: as the step shows it

function partKey(name, home) {
  return `${name}@${home.map((value) => Math.round(value / HOME_GRID_MM)).join()}`;
}

function asTheViewerWants(piece) {
  const transparency = transparencyOf[piece.part];
  if (transparency === undefined) return piece;
  const opacity = 1 - transparency;
  return {
    ...piece, opacity, solid: opacity === 1, hidden: opacity === 0, setByViewer: opacity < 1, pane: false, ghost: false,
  };
}

function setTransparency(part, transparency) {
  if (transparency === null) delete transparencyOf[part];
  else transparencyOf[part] = transparency;
  byId('show-all-parts').hidden = !Object.keys(transparencyOf).length;
  wake();
}

function showAllParts() {
  Object.keys(transparencyOf).forEach((part) => setTransparency(part, null));
  showPartControls();
}

// ---- Camera

// A framing says what a camera shows: the point it looks at (center), half the height and width
// that must fit, and its angles in degrees.
const FOCAL = 3.6;
const NEAR_PLANE_BEFORE_CENTER_MM = 520;
const FAR_PLANE_BEHIND_CENTER_MM = 700;
const STEEPEST_DEGREES = 89;
const UPSIDE_DOWN = 180; // an elevation about this one shows the picture turned over
const CAMERA_EASE_PER_SECOND = 5;
const CAMERA_EASE_PER_SECOND_ON_THE_WAY = 9;
const CAMERA_AT_REST = 0.05;

const camera = {
  shown: { center: [0, 125, -8], halfHeight: 150, halfWidth: 150, azimuth: -38, elevation: 38 },
  aim: null, // the framing of the entry shown; the shown framing eases towards it
  byHand: { azimuth: 0, elevation: 0, zoom: 1, pan: [0, 0, 0] }, // what the viewer has added to the aim
  keepAngle: false,
};

function cameraAxes(azimuth, elevation) {
  const turn = radians(azimuth);
  const height = radians(elevation);
  const toCamera = [Math.cos(height) * Math.cos(turn), Math.cos(height) * Math.sin(turn), Math.sin(height)];
  const right = [-Math.sin(turn), Math.cos(turn), 0];
  return { toCamera, right, up: cross(toCamera, right) };
}

function boxCorners(piece) {
  const mesh = guide.mesh[piece.m];
  const corners = [];
  for (let i = 0; i < 8; i++) {
    const corner = AXES.map((axis) => (i & (1 << axis) ? mesh.hi[axis] : mesh.lo[axis]));
    corners.push(add(rotate(piece.r, corner), piece.t));
  }
  return corners;
}

function boxAround(points) {
  const low = [1e9, 1e9, 1e9];
  const high = [-1e9, -1e9, -1e9];
  points.forEach((point) => {
    AXES.forEach((axis) => {
      low[axis] = Math.min(low[axis], point[axis]);
      high[axis] = Math.max(high[axis], point[axis]);
    });
  });
  return { low, high, middle: AXES.map((axis) => (low[axis] + high[axis]) / 2) };
}

// Some points seen from an angle: the middle of the picture they make and half its width and height.
// boxMiddle and boxRadius: the middle of their box and half its diagonal.
function frameAround(points, azimuth, elevation) {
  const box = boxAround(points);
  const axes = cameraAxes(azimuth, elevation);
  let [left, right, bottom, top] = [1e9, -1e9, 1e9, -1e9];
  points.forEach((point) => {
    const fromMiddle = subtract(point, box.middle);
    const across = dot(fromMiddle, axes.right);
    const upward = dot(fromMiddle, axes.up);
    left = Math.min(left, across);
    right = Math.max(right, across);
    bottom = Math.min(bottom, upward);
    top = Math.max(top, upward);
  });
  return {
    center: addScaled(addScaled(box.middle, axes.right, (left + right) / 2), axes.up, (bottom + top) / 2),
    halfWidth: (right - left) / 2,
    halfHeight: (top - bottom) / 2,
    boxMiddle: box.middle,
    boxRadius: Math.hypot(box.high[0] - box.low[0], box.high[1] - box.low[1], box.high[2] - box.low[2]) / 2,
  };
}

function pointsOfStep(index) {
  let points = [];
  partsOfEntry(index).forEach((part) => {
    if (!part.g) points = points.concat(boxCorners(part));
  });
  hardwareOfEntry(index).forEach((hardware) => {
    hardware.pos.forEach((place, i) => points.push(add(place, pulledOut(hardware, i, 1))));
  });
  return points;
}

// On a phone the controls cover the lower part of the picture, so the car stands higher in it.
function crashFraming(view) {
  const LOWER_MM = 75;
  if (!matchMedia(PHONE_LAYOUT).matches) return view;
  return { ...view, center: add(view.center, [0, 0, -LOWER_MM]) };
}

// Inserts are melted in from above, so a part that takes them from below is shown turned over, as it lies on the
// table: from the same place, but with the camera's top at the bottom.
function cameraOfStep(step) {
  const [azimuth, elevation] = step.cam;
  const fromBelow = (step.hw || []).map((key) => guide.hw[key])
    .some((hardware) => hardware.typ.startsWith('i_') && hardware.frm[2] < -0.5);
  return fromBelow && elevation < 0 ? [azimuth + 180, UPSIDE_DOWN - elevation] : [azimuth, elevation];
}

function isTurnedOver(elevation) {
  return elevation > 90;
}

function withinReach(elevation, aimElevation) {
  const level = isTurnedOver(aimElevation) ? UPSIDE_DOWN : 0;
  return clamp(elevation, level - STEEPEST_DEGREES, level + STEEPEST_DEGREES);
}

// Air around what a picture shows, so it does not fill the view.
const AIR_AROUND_THE_WHOLE = 1.85;
const AIR_AROUND_A_STEP = 1.15;

function framingOf(index) {
  if (crash.scene) return crashFraming(crash.scene.view);
  const air = showsWholeCar(timeline[index]) ? AIR_AROUND_THE_WHOLE : AIR_AROUND_A_STEP;
  const framing = closeFramingOf(index);
  return { ...framing, halfHeight: framing.halfHeight * air, halfWidth: framing.halfWidth * air };
}

function closeFramingOf(index) {
  const entry = timeline[index];
  if (showsWholeCar(entry)) return colorsOpen() ? besideColors(guide.page.framing) : guide.page.framing;
  const [azimuth, elevation] = cameraOfStep(entry.step);
  const origin = originOf(entry);
  const ball = entry.step.fit;
  if (ball) return { center: add(ball.c, origin), halfHeight: ball.r, halfWidth: ball.r, azimuth, elevation };
  const frame = frameAround(pointsOfStep(index), azimuth, elevation);
  const MARGIN_MM = 8;
  return {
    center: add(frame.center, origin),
    halfWidth: frame.halfWidth * 1.2 + MARGIN_MM,
    halfHeight: frame.halfHeight * 1.3 + MARGIN_MM,
    azimuth,
    elevation,
  };
}

function shortestTurn(fromDegrees, toDegrees) {
  const turn = (toDegrees - fromDegrees) % 360;
  if (turn > 180) return turn - 360;
  return turn < -180 ? turn + 360 : turn;
}

function multiply4(projection, view) {
  const product = [];
  for (let column = 0; column < 4; column++) {
    for (let row = 0; row < 4; row++) {
      let sum = 0;
      for (let k = 0; k < 4; k++) sum += projection[k * 4 + row] * view[column * 4 + k];
      product[column * 4 + row] = sum;
    }
  }
  return product;
}

// What a camera with this framing sees in a picture of this size: the matrix for WebGL, where the camera
// stands, and how many mm one pixel is at the point it looks at.
function lensOf(framing, zoom, width, height) {
  const axes = cameraAxes(framing.azimuth, framing.elevation);
  const { toCamera, right, up } = axes;
  const aspect = width / height;
  const distance = (Math.max(framing.halfHeight, framing.halfWidth / aspect) * FOCAL) / zoom;
  const near = Math.max(1, distance - NEAR_PLANE_BEFORE_CENTER_MM);
  const far = distance + FAR_PLANE_BEHIND_CENTER_MM;
  const position = addScaled(framing.center, toCamera, distance);
  const view = [
    right[0], up[0], toCamera[0], 0,
    right[1], up[1], toCamera[1], 0,
    right[2], up[2], toCamera[2], 0,
    -dot(right, position), -dot(up, position), -dot(toCamera, position), 1,
  ];
  const projection = [
    FOCAL / aspect, 0, 0, 0,
    0, FOCAL, 0, 0,
    0, 0, (far + near) / (near - far), -1,
    0, 0, (2 * far * near) / (near - far), 0,
  ];
  return {
    viewProjection: multiply4(projection, view),
    eye: toCamera,
    position,
    mmPerPixel: (distance / FOCAL / height) * 2,
    axes,
  };
}

// Moves the shown framing a share of the way to its aim. Returns whether it is still on its way.
function easeCamera(width, height, dt) {
  const { aim, byHand, shown: view } = camera;
  const rate = playback.goal === null ? CAMERA_EASE_PER_SECOND : CAMERA_EASE_PER_SECOND_ON_THE_WAY;
  const share = reducedMotion ? 1 : 1 - Math.exp(-dt * rate);
  const azimuth = aim.azimuth + byHand.azimuth;
  const elevation = withinReach(aim.elevation + byHand.elevation, aim.elevation);
  const center = add(aim.center, byHand.pan);
  let left = 0;
  view.center = view.center.map((value, axis) => {
    left = Math.max(left, Math.abs(center[axis] - value));
    return value + (center[axis] - value) * share;
  });
  ['halfHeight', 'halfWidth'].forEach((size) => {
    left = Math.max(left, Math.abs(aim[size] - view[size]));
    view[size] += (aim[size] - view[size]) * share;
  });
  // a view being dragged follows the hand at once
  const angleShare = dragging ? 1 : share;
  const azimuthLeft = shortestTurn(view.azimuth, azimuth);
  const elevationLeft = elevation - view.elevation;
  left = Math.max(left, Math.abs(azimuthLeft), Math.abs(elevationLeft));
  view.azimuth += azimuthLeft * angleShare;
  view.elevation += elevationLeft * angleShare;
  shown.lens = lensOf(view, byHand.zoom, width, height);
  return left > CAMERA_AT_REST;
}

function aimCameraAt(index) {
  const previousAim = camera.aim;
  const byHand = camera.byHand;
  camera.aim = framingOf(index);
  const sameWayUp = previousAim && isTurnedOver(previousAim.elevation) === isTurnedOver(camera.aim.elevation);
  if (camera.keepAngle && sameWayUp) {
    byHand.azimuth = shortestTurn(camera.aim.azimuth, previousAim.azimuth + byHand.azimuth);
    byHand.elevation = previousAim.elevation + byHand.elevation - camera.aim.elevation;
  } else {
    byHand.azimuth = 0;
    byHand.elevation = 0;
  }
  byHand.zoom = 1;
  byHand.pan = [0, 0, 0];
}

function resetView() {
  if (!crash.scene) straightenCar();
  camera.byHand = { azimuth: 0, elevation: 0, zoom: 1, pan: [0, 0, 0] };
  wake();
}

function toScreen(point, width, height) {
  const matrix = shown.lens.viewProjection;
  const [x, y, z] = point;
  const depth = matrix[3] * x + matrix[7] * y + matrix[11] * z + matrix[15];
  const across = (matrix[0] * x + matrix[4] * y + matrix[8] * z + matrix[12]) / depth;
  const upward = (matrix[1] * x + matrix[5] * y + matrix[9] * z + matrix[13]) / depth;
  return [((1 + across) * width) / 2, ((1 - upward) * height) / 2];
}

// The body sinks by its lift, so the whole picture is drawn that much lower along z.
function lowerPicture(lens, lift) {
  for (let row = 0; row < 4; row++) lens.viewProjection[12 + row] -= lift * lens.viewProjection[8 + row];
}

// ---- Labels in the picture

// A label has its element and what it points at: a piece, a hardware (all its places, or one), or a point.
// A label of the finished car also has the chapter it jumps to.
let labels = [];
let labelsOn = true;

const LABEL_GAP = 4;
const LABEL_BESIDE_ANCHOR = 16;
const LABEL_FROM_EDGE = 6;
const LABEL_COLUMN_HALF_WIDTH = 520;
const TABLE_MESH = 'table_0'; // the table may lie under labels
const LABEL_FROM_PIECES = 44;
const LABEL_FROM_PIECES_IN_NARROW_PICTURE = 18;
const LONGEST_LINE_TO_A_ROW = 130;
const NARROW_PICTURE = 600; // rows of labels would run into each other in it, except the few short ones of a test's results
const ARROW_HEAD_LENGTH = 11;
const ARROW_HEAD_HALF_WIDTH = 4.5;
const SPREAD_ROUNDS = 60;
const LEADER_FROM = 3; // no arrow for a label that sits on its anchor
const LEADER_COLOR = '#2a211f';
const PULL_LINES_FROM = 0.03;

function labelElement(text, kind, color) {
  const element = document.createElement(kind === 'jump' ? 'button' : 'span');
  element.className = `picture-label ${kind}`;
  element.textContent = text;
  if (color) element.style.setProperty('--its-color', color);
  byId('label-layer').appendChild(element);
  return element;
}

function chapterLabels() {
  const made = [];
  guide.car.forEach((piece) => {
    if (!piece.id || made.some((label) => label.chapterId === piece.id)) return;
    const element = labelElement(guide.scenes[piece.id].name, 'jump');
    element.onclick = () => goTo(firstEntryOf[piece.id]);
    made.push({ element, piece, chapterId: piece.id });
  });
  return made;
}

// A label that starts with a count ("4 × M3×12") stands for all places at once.
function hardwareLabels(hardware) {
  if (!hardware.lab) return [];
  const forAll = /^\d+ ×/.test(hardware.lab);
  const count = forAll || hardware.first ? 1 : hardware.pos.length;
  const made = [];
  for (let placeNumber = 0; placeNumber < count; placeNumber++) {
    const element = labelElement(hardware.lab, `screw ${hardware.typ}`, guide.col[hardware.typ]);
    made.push({ element, hardware, placeNumber: forAll ? -1 : placeNumber });
  }
  return made;
}

// How a test turned out, right or wrong.
function verdictElement(words, isGood) {
  return labelElement(`${isGood ? '✓' : '✗'} ${words}`, isGood ? 'mark good' : 'mark bad');
}

function stepLabels(entry) {
  const made = [];
  shown.hardware.forEach((hardware) => made.push(...hardwareLabels(hardware)));
  const marks = (isStep(entry) && entry.step.marks) || [];
  marks.forEach(([words, point, { good, on } = {}]) => made.push(good === undefined
    ? { element: labelElement(words, 'mark'), point, on }
    : { element: verdictElement(words, good), point, verdict: { on } }));
  shown.parts.forEach((piece) => {
    if (piece.lab) made.push({ element: labelElement(piece.lab, 'mark'), piece });
  });
  return made;
}

function crashLabels() {
  return crash.scene.marks.map((mark) => ({ element: labelElement(mark.words, 'screw', colorOfMark(mark)), mark }));
}

function makeLabels(entry) {
  byId('label-layer').textContent = '';
  if (crash.scene) {
    labels = crashLabels();
    return;
  }
  labels = entry.kind === 'end' ? chapterLabels() : stepLabels(entry);
}

function hardwareAnchor(label, apart) {
  const hardware = label.hardware;
  const numbers = label.placeNumber < 0 ? hardware.pos.map((_, i) => i) : [label.placeNumber];
  const places = numbers.map((number) => placeOfHardware(hardware, number, apart));
  const halfLength = guide.len[hardware.typ] / 2;
  const anchor = [0, 0, 0];
  places.forEach((place) => {
    AXES.forEach((axis) => {
      anchor[axis] += (place[axis] + hardware.dir[axis] * halfLength) / places.length;
    });
  });
  return anchor;
}

// Where a labeled piece of the step is now, also while a procedure moves it.
function placeOfLabeledPiece(piece, apart) {
  const place = placeInStep(piece, apart, shown.origin);
  return piece.tk ? placeInProcedure(piece.tk, place, shown.seconds, shown.origin) : place;
}

// The point in space a label points at.
function anchorOf(label, apart) {
  if (label.mark) return placeInCrash({ t: label.mark.at, r: null }, 'car', label.mark.car[0]).t;
  if (label.piece) {
    const piece = label.piece;
    const place = label.chapterId ? piece : placeOfLabeledPiece(piece, apart);
    return add(rotate(place.r, boxMiddle(guide.mesh[piece.m])), place.t);
  }
  if (label.point) return add(label.point, shown.origin);
  if (label.hardware.at) return add(label.hardware.at, shown.origin);
  return hardwareAnchor(label, apart);
}

function isVerdictShown({ verdict }) {
  return Boolean(verdict) && (!verdict.on || insideAnySpan(verdict.on, shown.seconds));
}

function isLabelOfHiddenPart({ piece, hardware, placeNumber, verdict, on }) {
  if (on && !insideAnySpan(on, shown.seconds)) return true;
  if (verdict) return !isVerdictShown({ verdict });
  if (piece && labels.some(isVerdictShown)) return true; // the results have the picture to themselves
  if (piece && piece.tk && piece.tk.on && !insideAnySpan(piece.tk.on, shown.seconds)) return true;
  const isHidden = (name, home) => transparencyOf[partKey(name, add(home, shown.origin))] === 1;
  if (piece && !crash.scene && isStep(timeline[shown.index])) return isHidden(guide.drawn[piece.m] || piece.m, piece.t);
  if (!hardware) return false;
  const places = placeNumber < 0 ? hardware.pos : [hardware.pos[placeNumber]];
  return places.every((place) => isHidden(hardware.typ, place));
}

// Each label as a box beside its anchor: on the side of the picture the anchor is in.
function labelBoxes(apart, width, height) {
  return labels.map((label) => {
    const [anchorX, anchorY] = toScreen(anchorOf(label, apart), width, height);
    const boxWidth = label.element.offsetWidth;
    const boxHeight = label.element.offsetHeight;
    return {
      label,
      anchorX,
      anchorY,
      width: boxWidth,
      height: boxHeight,
      x: anchorX + (anchorX > width / 2 ? LABEL_BESIDE_ANCHOR : -LABEL_BESIDE_ANCHOR - boxWidth),
      y: anchorY - boxHeight / 2,
    };
  });
}

// The corners a mesh reaches furthest with, looking along the edges, faces and corners of a cube.
const farCornersOfMesh = {};

function farCorners(meshName) {
  if (farCornersOfMesh[meshName]) return farCornersOfMesh[meshName];
  const mesh = guide.mesh[meshName];
  const steps = new Uint16Array(bytesOf(mesh.p));
  const furthest = [];
  for (let way = 0; way < 27; way++) {
    const [x, y, z] = [(way % 3) - 1, (Math.floor(way / 3) % 3) - 1, Math.floor(way / 9) - 1];
    let best = 0;
    let reach = -Infinity;
    for (let i = 0; i < steps.length; i += 3) {
      const along = x * steps[i] + y * steps[i + 1] + z * steps[i + 2];
      if (along > reach) [best, reach] = [i, along];
    }
    furthest.push(AXES.map((axis) => mesh.lo[axis] + steps[best + axis] * mesh.s));
  }
  farCornersOfMesh[meshName] = furthest;
  return furthest;
}

function cornersOfPiece(meshName, place) {
  return farCorners(meshName).map((corner) => add(rotate(place.r, corner), place.t));
}

function endsOfHardware(hardware, apart) {
  return hardware.pos.flatMap((_, i) => {
    const end = placeOfHardware(hardware, i, apart);
    return [end, addScaled(end, hardware.dir, guide.len[hardware.typ])];
  });
}

// The part of the picture some points take up.
function outlineOf(points, width, height) {
  const outline = { left: Infinity, right: -Infinity, top: Infinity, bottom: -Infinity };
  points.forEach((point) => {
    const [x, y] = toScreen(point, width, height);
    outline.left = Math.min(outline.left, x);
    outline.right = Math.max(outline.right, x);
    outline.top = Math.min(outline.top, y);
    outline.bottom = Math.max(outline.bottom, y);
  });
  return outline;
}

// What a label should keep clear of: all of this step's pieces and screws. Where they fill the picture, as
// the case does around a small part, at least the ones that carry a label.
function outlinesOfStep(apart, width, height) {
  const screws = shown.hardware.flatMap((hardware) => endsOfHardware(hardware, apart));
  const all = stepPieces(apart).filter((piece) => piece.solid && piece.mesh !== TABLE_MESH).flatMap((piece) => cornersOfPiece(piece.mesh, piece));
  const labeled = labels.filter((label) => label.piece)
    .flatMap(({ piece }) => cornersOfPiece(piece.m, placeOfLabeledPiece(piece, apart)));
  return [all, labeled].map((points) => points.concat(screws)).filter((points) => points.length)
    .map((points) => outlineOf(points, width, height));
}

// Where the label's line ends: the edge of its piece, or the one of its screws, that is nearest to that side.
function anchorTowards(box, side, apart, width, height) {
  const { piece, hardware, placeNumber } = box.label;
  let points = [];
  if (piece) points = cornersOfPiece(piece.m, placeOfLabeledPiece(piece, apart));
  else if (hardware && !hardware.at && placeNumber < 0) {
    points = hardware.pos.map((place, i) => hardwareAnchor({ hardware, placeNumber: i }, apart));
  }
  const reach = { left: ([x]) => -x, right: ([x]) => x, above: ([, y]) => -y, below: ([, y]) => y }[side];
  const spots = points.map((point) => toScreen(point, width, height));
  if (!spots.length) return;
  [box.anchorX, box.anchorY] = spots.reduce((best, spot) => (reach(spot) > reach(best) ? spot : best));
}

// Labels in rows, each as near its anchor as the row allows. The next row stands further out.
function alignInRows(boxes, firstY, outward, width) {
  const rowEnds = [];
  boxes.sort((a, b) => a.anchorX - b.anchorX).forEach((box) => {
    const wanted = clamp(box.anchorX - box.width / 2, LABEL_FROM_EDGE, width - box.width - LABEL_FROM_EDGE);
    let row = rowEnds.findIndex((end) => end + LABEL_GAP + box.width <= width - LABEL_FROM_EDGE);
    if (row < 0) row = rowEnds.push(LABEL_FROM_EDGE - LABEL_GAP) - 1;
    box.x = Math.max(wanted, rowEnds[row] + LABEL_GAP);
    box.y = firstY + outward * row * (box.height + LABEL_GAP) - (outward < 0 ? box.height : 0);
    rowEnds[row] = box.x + box.width;
  });
}

function labelDistance(width) {
  return width < NARROW_PICTURE ? LABEL_FROM_PIECES_IN_NARROW_PICTURE : LABEL_FROM_PIECES;
}

// The side of an outline that has room for a label, the side its anchor is on first.
function sideWithRoom(box, outline, width, height) {
  const across = box.width + labelDistance(width) + LABEL_FROM_EDGE;
  const upright = width < NARROW_PICTURE && !box.label.verdict ? Infinity : box.height + labelDistance(width) + LABEL_FROM_EDGE;
  const room = {
    left: outline.left >= across,
    right: width - outline.right >= across,
    above: outline.top - labelsTop() >= upright && box.anchorY - outline.top <= LONGEST_LINE_TO_A_ROW,
    below: height - outline.bottom >= upright && outline.bottom - box.anchorY <= LONGEST_LINE_TO_A_ROW,
  };
  const besides = box.anchorX < (outline.left + outline.right) / 2 ? ['left', 'right'] : ['right', 'left'];
  const overs = box.anchorY < (outline.top + outline.bottom) / 2 ? ['above', 'below'] : ['below', 'above'];
  return [...besides, ...overs].find((side) => room[side]);
}

// Labels stand clear of the step's pieces: in a column left or right of them, or in rows above or below them
// where those sides are full. A label with no room anywhere stands at the edge of the picture.
function alignBesidePieces(boxes, apart, width, height) {
  const distance = labelDistance(width);
  outlinesOfStep(apart, width, height).forEach((outline) => {
    const rows = { above: [], below: [] };
    boxes.filter((box) => !box.side).forEach((box) => {
      box.side = sideWithRoom(box, outline, width, height);
      if (!box.side) return;
      anchorTowards(box, box.side, apart, width, height);
      box.y = box.anchorY - box.height / 2;
      if (box.side === 'left') box.x = outline.left - distance - box.width;
      else if (box.side === 'right') box.x = outline.right + distance;
      else rows[box.side].push(box);
    });
    alignInRows(rows.above, outline.top - distance, -1, width);
    alignInRows(rows.below, outline.bottom + distance, 1, width);
  });
  boxes.filter((box) => !box.side).forEach((box) => {
    const side = box.anchorX < width / 2 ? 'left' : 'right';
    anchorTowards(box, side, apart, width, height);
    box.x = side === 'left' ? LABEL_FROM_EDGE : width - box.width - LABEL_FROM_EDGE;
    box.y = box.anchorY - box.height / 2;
  });
}

// The finished car's labels stand in two columns, left and right of the car.
function alignInColumns(boxes, width) {
  const middle = width / 2;
  const reach = Math.min(middle, LABEL_COLUMN_HALF_WIDTH);
  const byAnchor = boxes.slice().sort((a, b) => a.anchorX - b.anchorX);
  byAnchor.forEach((box, i) => {
    box.x = i < byAnchor.length / 2 ? middle - reach + 8 : middle + reach - box.width - 8;
  });
}

function pushApart(a, b) {
  const overlapX = Math.min(a.x + a.width, b.x + b.width) - Math.max(a.x, b.x);
  const overlapY = Math.min(a.y + a.height, b.y + b.height) - Math.max(a.y, b.y) + LABEL_GAP;
  if (overlapX <= 0 || overlapY <= 0) return false;
  const half = ((a.y <= b.y ? 1 : -1) * overlapY) / 2;
  a.y -= half;
  b.y += half;
  return true;
}

function labelsTop() {
  return byId('view-tools').offsetHeight + 20;
}

function barsAtTheBottom() {
  return [byId('car-controls'), byId('procedure-controls'), byId('overview-note')].filter((bar) => !bar.hidden);
}

// Labels that overlap push each other apart, and all stay inside the picture: below the buttons at the top
// and above the bars of controls at the bottom.
function spreadLabels(boxes, width, height) {
  const top = labelsTop();
  const bars = barsAtTheBottom();
  const floorOf = (box) => {
    let floor = height - 8;
    bars.forEach((bar) => {
      const overBar = box.x < bar.offsetLeft + bar.offsetWidth && box.x + box.width > bar.offsetLeft;
      if (overBar) floor = Math.min(floor, bar.offsetTop - 6);
    });
    return floor;
  };
  for (let round = 0; round < SPREAD_ROUNDS; round++) {
    let pushed = false;
    for (let i = 0; i < boxes.length; i++) {
      for (let j = i + 1; j < boxes.length; j++) {
        if (pushApart(boxes[i], boxes[j])) pushed = true;
      }
    }
    boxes.forEach((box) => {
      box.x = clamp(box.x, LABEL_FROM_EDGE, width - box.width - LABEL_FROM_EDGE);
      box.y = clamp(box.y, top, floorOf(box) - box.height);
    });
    if (!pushed) break;
  }
}

// An arrow from the label to what it names, with a light edge that keeps it visible on dark pieces.
function drawLeader(context, box) {
  const [tipX, tipY] = [box.anchorX, box.anchorY];
  const fromX = clamp(tipX, box.x, box.x + box.width);
  const fromY = clamp(tipY, box.y, box.y + box.height);
  const length = Math.hypot(tipX - fromX, tipY - fromY);
  if (length <= LEADER_FROM) return;
  const [alongX, alongY] = [(tipX - fromX) / length, (tipY - fromY) / length];
  const head = Math.min(ARROW_HEAD_LENGTH, length);
  const [neckX, neckY] = [tipX - alongX * head, tipY - alongY * head];
  const line = new Path2D();
  line.moveTo(fromX, fromY);
  line.lineTo(neckX, neckY);
  const arrowHead = new Path2D();
  arrowHead.moveTo(tipX, tipY);
  [1, -1].forEach((side) => {
    arrowHead.lineTo(neckX - alongY * side * ARROW_HEAD_HALF_WIDTH, neckY + alongX * side * ARROW_HEAD_HALF_WIDTH);
  });
  arrowHead.closePath();
  context.lineJoin = 'round';
  context.strokeStyle = '#fffc';
  context.lineWidth = 4;
  context.stroke(line);
  context.lineWidth = 3;
  context.stroke(arrowHead);
  context.strokeStyle = LEADER_COLOR;
  context.lineWidth = 1.6;
  context.stroke(line);
  context.fillStyle = LEADER_COLOR;
  context.fill(arrowHead);
}

// A dashed line from each screw's hole to where the screw hangs while the step's pieces are apart.
function drawPullLines(context, apart, width, height) {
  shown.hardware.filter((hardware) => shareApartOf(hardware) > PULL_LINES_FROM).forEach((hardware) => {
    hardware.pos.forEach((_, i) => {
      const hole = toScreen(placeOfHardware(hardware, i, apart, 0), width, height);
      const hanging = toScreen(placeOfHardware(hardware, i, apart), width, height);
      context.setLineDash([4, 4]);
      context.strokeStyle = '#0008';
      context.lineWidth = 1.2;
      context.beginPath();
      context.moveTo(hole[0], hole[1]);
      context.lineTo(hanging[0], hanging[1]);
      context.stroke();
    });
  });
}

function clearedLineCanvas(width, height, pixelRatio) {
  const canvas = byId('leader-lines');
  const context = canvas.getContext('2d');
  const widthPx = Math.round(width * pixelRatio);
  const heightPx = Math.round(height * pixelRatio);
  if (canvas.width !== widthPx || canvas.height !== heightPx) {
    canvas.width = widthPx;
    canvas.height = heightPx;
  }
  context.setTransform(pixelRatio, 0, 0, pixelRatio, 0, 0);
  context.clearRect(0, 0, width, height);
  return context;
}

// An arrow to where the car is hit, from the side the push comes from.
function drawCrashArrow(context, width, height) {
  const scene = crash.scene;
  if (crash.seconds < scene.hitAt - CRASH_ARROW_SECONDS_BEFORE_HIT) return;
  const [tipX, tipY] = toScreen(scene.tip, width, height);
  const [tailX, tailY] = toScreen(addScaled(scene.tip, scene.from, CRASH_ARROW_MM), width, height);
  const angle = Math.atan2(tipY - tailY, tipX - tailX);
  const HEAD = 15;
  context.strokeStyle = CRASH_RANK_COLORS[1];
  context.fillStyle = CRASH_RANK_COLORS[1];
  context.lineWidth = 5;
  context.beginPath();
  context.moveTo(tailX, tailY);
  context.lineTo(tipX - HEAD * Math.cos(angle), tipY - HEAD * Math.sin(angle));
  context.stroke();
  context.beginPath();
  context.moveTo(tipX, tipY);
  [-0.45, 0.45].forEach((side) => {
    context.lineTo(tipX - HEAD * 1.5 * Math.cos(angle + side), tipY - HEAD * 1.5 * Math.sin(angle + side));
  });
  context.fill();
}

function placeLabels(width, height, pixelRatio, apart) {
  const context = clearedLineCanvas(width, height, pixelRatio);
  drawPullLines(context, apart, width, height);
  context.setLineDash([]);
  if (crash.scene) drawCrashArrow(context, width, height);
  const labelsShown = labelsOn && !colorsOpen() && !(crash.scene && !crashHasHit());
  byId('label-layer').style.visibility = labelsShown ? '' : 'hidden';
  if (!labelsShown) return;
  labels.forEach((label) => { label.element.hidden = isLabelOfHiddenPart(label); });
  const boxes = labelBoxes(apart, width, height).filter((box) => !box.label.element.hidden);
  if (timeline[shown.index].kind === 'end' && !crash.scene) alignInColumns(boxes, width);
  if (isStep(timeline[shown.index]) && !crash.scene) alignBesidePieces(boxes, apart, width, height);
  spreadLabels(boxes, width, height);
  boxes.forEach((box) => {
    box.label.element.style.transform = `translate(${box.x.toFixed(1)}px,${box.y.toFixed(1)}px)`;
    drawLeader(context, box);
  });
}

// ---- Entering an entry of the timeline, and drawing one frame

function enterEntry(index) {
  if (colorsOpen() && index !== LAST) openColors(false);
  const entry = timeline[index];
  crash.scene = null;
  shown.index = index;
  shown.parts = partsOfEntry(index);
  shown.hardware = hardwareOfEntry(index);
  hangHardwareOnParts();
  shown.earlierHardware = isStep(entry) ? (entry.step.old || []).map((key) => guide.hw[key]) : [];
  shown.kept = (isStep(entry) && entry.step.kept) || [];
  shown.ridingHardware = isStep(entry) ? entry.step.rides : null;
  shown.restOfCar = restOfCarAt(index);
  shown.origin = isStep(entry) ? originOf(entry) : [0, 0, 0];
  shown.carMoves = carCanMove(entry);
  byId('car-controls').hidden = !shown.carMoves;
  byId('crash-chip').hidden = entry.kind !== 'end';
  showCrashControls();
  if (!shown.carMoves) straightenCar();
  aimCameraAt(index);
  makeLabels(entry);
  shown.seconds = 0;
  byId('procedure-controls').hidden = !procedureAt(index);
  byId('overview-note').hidden = !(isStep(entry) && entry.step.overview);
  showCard(index);
  letGoOfPart();
  listBoughtParts();
}

// A screw going in shows which way it turns: clockwise, seen from its head.
function drawScrewArrows(apart) {
  const MESH = 'turn_arrow';
  const COLOR = '#e0452b';
  const TURNS_ON_THE_WAY_IN = 1.5;
  shown.hardware.filter((hardware) => hardware.typ.startsWith('s_')).forEach((hardware) => {
    const turn = rotationAbout(hardware.dir, -shareApartOf(hardware) * TURNS_ON_THE_WAY_IN * 2 * Math.PI);
    hardware.pos.forEach((_, i) => {
      const at = placeOfHardware(hardware, i, apart);
      drawMesh(MESH, colorOf(COLOR), 1, turnedAbout({ t: at, r: rotationFromUp(hardware.dir) }, at, turn));
    });
  });
}

// The bottom plate as a tinted pane: its depth goes down first, so only its nearest surface is tinted
// and its two halves read as one.
function drawPane(pieces) {
  if (!pieces.length) return;
  gl.colorMask(false, false, false, false);
  pieces.forEach((piece) => drawMesh(piece.mesh, [0, 0, 0], 1, piece));
  gl.colorMask(true, true, true, true);
  pieces.forEach((piece) => {
    drawMesh(piece.mesh, colorOf(piece.color), piece.opacity, piece, { opacity: PANE_EDGE_OPACITY });
  });
}

// Parts the viewer made see-through, the farthest first, so each shows through the ones before it.
function drawPartsSetByViewer(pieces) {
  pieces.map((piece) => [middleOnScreenDepth(piece), piece]).sort((a, b) => a[0] - b[0]).forEach(([, piece]) => {
    gl.colorMask(false, false, false, false);
    drawMesh(piece.mesh, [0, 0, 0], 1, piece);
    gl.colorMask(true, true, true, true);
    const edges = Math.min(1, piece.opacity + VIEWER_EDGE_OPACITY_MORE);
    drawMesh(piece.mesh, colorOf(piece.color), piece.opacity, piece, { opacity: edges });
  });
}

function drawFaintPieces(pieces) {
  gl.depthMask(false);
  pieces.forEach((piece) => {
    drawMesh(piece.mesh, colorOf(piece.color), piece.opacity, piece, { ghost: piece.ghost });
  });
  gl.depthMask(true);
}

function drawPicture(apart, widthPx, heightPx, pixelRatio) {
  const pieces = shown.pieces.filter((piece) => !piece.hidden);
  const chosenRow = hoveredPart || chosenPart;
  beginPicture(widthPx, heightPx, shown.lens);
  pieces.filter((piece) => piece.solid)
    .forEach((piece) => drawMesh(piece.mesh, colorOf(piece.color), 1, piece, { finish: piece.finish }));
  drawScrewArrows(apart);
  drawPane(pieces.filter((piece) => piece.pane));
  drawPartsSetByViewer(pieces.filter((piece) => piece.setByViewer));
  drawFaintPieces(pieces.filter((piece) => !piece.solid && !piece.pane && !piece.setByViewer));
  const isChosen = (piece) => (chosenRow ? piece.boughtRow === chosenRow : clickedPart && piece.part === clickedPart);
  const outlined = pieces.filter((piece) => piece.outlined || isChosen(piece));
  drawOutlined(outlined, widthPx, heightPx, pixelRatio);
}

// Returns whether the camera is still moving.
function drawFrame(dt) {
  const stage = byId('stage');
  const width = stage.clientWidth;
  const height = stage.clientHeight;
  const pixelRatio = Math.min(MAX_PIXEL_RATIO, window.devicePixelRatio || 1);
  if (!width || !height) return false;
  const index = Math.min(LAST, Math.floor(playback.time));
  const stepShare = playback.time - index;
  if (index !== shown.index) enterEntry(index);
  const procedure = procedureAt(index);
  shown.seconds = procedure ? Math.min(1, stepShare / STEP_DONE) * procedure.len : 0;
  if (procedure) showProcedureReading(procedure);
  const shares = isStep(timeline[index]) && !procedure ? sharesApart(stepShare) : { early: 0, parts: 0, hardware: 0 };
  const apart = shares.parts;
  shown.hardwareApart = shares.hardware;
  shown.earlyApart = shares.early;
  const cameraMoving = easeCamera(width, height, dt);
  car.bodyLift = bodyLiftNow();
  lowerPicture(shown.lens, car.bodyLift);
  shown.pieces = piecesToDraw(apart);
  if (gl) drawPicture(apart, Math.round(width * pixelRatio), Math.round(height * pixelRatio), pixelRatio);
  placeLabels(width, height, pixelRatio, apart);
  placeBubble();
  return cameraMoving;
}

// ---- The clock: playing, and running forward or back to a chosen step

const SLOWEST_RUN_ENTRIES_PER_SECOND = 4;
const LONGEST_RUN_SECONDS = 1.6;
const LONGEST_FRAME_SECONDS = 0.05;
const FIRST_FRAME_SECONDS = 0.016;
const PHONE_LAYOUT = '(max-width:660px)'; // the width below which the stylesheet stacks the page

let awake = false;
let lastFrameAt = 0;

function wake() {
  if (awake) return;
  awake = true;
  lastFrameAt = 0;
  requestAnimationFrame(tick);
}

function stopPlayback() {
  playback.goal = null;
  playback.playing = false;
  playback.stopAt = null;
}

function playStepOnce(index) {
  playback.playing = true;
  playback.stopAt = index + STEP_DONE;
}

function runTowardsGoal(dt) {
  const left = playback.goal - playback.time;
  const stride = playback.goalSpeed * dt;
  if (Math.abs(left) > stride && !reducedMotion) {
    playback.time += left < 0 ? -stride : stride;
    return;
  }
  playback.time = playback.goal;
  playback.goal = null;
  if (reducedMotion) playback.time = Math.floor(playback.time) + STEP_DONE;
  else playStepOnce(Math.floor(playback.time));
}

// A procedure that was started on its own step plays again and again.
function playOn(dt) {
  const end = playback.stopAt === null ? LAST : playback.stopAt;
  const procedure = procedureAt(playback.time);
  playback.time = Math.min(end, playback.time + dt / (procedure ? procedure.len : STEP_SECONDS));
  if (playback.time < end) return;
  if (procedure && playback.stopAt !== null && !reducedMotion) {
    playback.time = Math.floor(playback.time) + STEP_BEGUN;
  } else {
    playback.playing = false;
    playback.stopAt = null;
  }
}

// Returns whether time is running.
function advanceTime(dt) {
  if (playback.goal !== null) runTowardsGoal(dt);
  else if (skim.direction) skimOn(dt);
  else if (car.spinning) car.motorTurn += dt * SPIN_RADIANS_PER_SECOND;
  else if (playback.playing) playOn(dt);
  else return false;
  return true;
}

function tick(timestamp) {
  const dt = lastFrameAt ? Math.min(LONGEST_FRAME_SECONDS, (timestamp - lastFrameAt) / 1000) : FIRST_FRAME_SECONDS;
  lastFrameAt = timestamp;
  if (car.steeringReturns) returnSteering(dt);
  const timeRuns = advanceTime(dt);
  advanceCrash(dt);
  const cameraMoving = drawFrame(dt);
  showProgress();
  if (crash.scene) showCrashReading();
  if (timeRuns || crash.playing || cameraMoving || dragging || car.steeringReturns) requestAnimationFrame(tick);
  else awake = false;
}

function hashOf(index) {
  const entry = timeline[index];
  if (!isStep(entry)) return entry.kind;
  return entry.chapterId + (entry.stepNumber ? `-${entry.stepNumber + 1}` : '');
}

// quiet: the address already names the entry.
function goTo(index, quiet) {
  if (matchMedia(PHONE_LAYOUT).matches) scrollTo(0, 0);
  const target = clamp(index, 0, LAST);
  playback.playing = false;
  playback.stopAt = null;
  playback.goal = target + (isStep(timeline[target]) ? STEP_BEGUN : 0);
  const entriesToRun = Math.abs(playback.goal - playback.time);
  playback.goalSpeed = Math.max(SLOWEST_RUN_ENTRIES_PER_SECOND, entriesToRun / LONGEST_RUN_SECONDS);
  if (!quiet) history.replaceState(null, '', `#${hashOf(target)}`);
  wake();
}

// ---- The step card, the list of steps and the progress bar

const menuRows = [];

function menuRow(index, text, className) {
  const row = document.createElement('button');
  row.type = 'button';
  row.className = className;
  row.textContent = text;
  row.onclick = () => goTo(index);
  menuRows[index] = row;
  return row;
}

function chapterHead(chapterId, chapterNumber) {
  const chapter = guide.scenes[chapterId];
  const head = document.createElement('button');
  head.type = 'button';
  head.className = 'chapter-head';
  const number = document.createElement('i');
  const name = document.createElement('b');
  number.textContent = chapterNumber + 1;
  name.textContent = chapter.name;
  head.append(number, name);
  head.setAttribute('aria-expanded', 'false');
  head.onclick = () => goTo(firstEntryOf[chapterId]);
  return head;
}

function chapterGroup(chapterId, chapterNumber) {
  const group = document.createElement('div');
  group.className = 'chapter';
  group.dataset.id = chapterId;
  const steps = document.createElement('div');
  steps.className = 'chapter-steps';
  guide.scenes[chapterId].steps.forEach((step, stepNumber) => {
    steps.appendChild(menuRow(firstEntryOf[chapterId] + stepNumber, step.t, 'row'));
  });
  group.append(chapterHead(chapterId, chapterNumber), steps);
  return group;
}

// The optional chapters stand in a section of their own, closed until the reader opens it or goes to one of them.
const optionalSection = document.createElement('details');

function fillOptionalSection(groups) {
  const summary = document.createElement('summary');
  const count = document.createElement('small');
  optionalSection.id = 'optional-parts';
  count.textContent = groups.length;
  summary.append('Optional parts ', count);
  optionalSection.append(summary, ...groups);
}

function buildMenu() {
  const menu = byId('menu');
  const groups = guide.order.map(chapterGroup);
  const optionalGroups = groups.filter((group) => guide.scenes[group.dataset.id].opt);
  menu.append(menuRow(0, 'Start', 'row top'), ...groups.filter((group) => !optionalGroups.includes(group)));
  if (optionalGroups.length) {
    fillOptionalSection(optionalGroups);
    menu.appendChild(optionalSection);
  }
  menu.appendChild(menuRow(LAST, guide.page.finished, 'row top'));
}

function openOptionalSectionFor(index) {
  const goingTo = playback.goal === null ? index : Math.floor(playback.goal);
  if (isOptional(timeline[goingTo])) optionalSection.open = true;
}

// One entry on or back. A closed optional section is passed over.
function neighborOf(index, direction) {
  const passOver = OPTIONAL_STEP_COUNT > 0 && !optionalSection.open;
  if (passOver && direction > 0 && index === STEP_COUNT) return LAST;
  if (passOver && direction < 0 && index === LAST) return STEP_COUNT;
  return index + direction;
}

function fillList(list, text) {
  list.textContent = '';
  list.hidden = !text;
  if (!text) return;
  text.split('\n').forEach((line) => {
    const item = document.createElement('li');
    item.textContent = line;
    list.appendChild(item);
  });
}

function capitalized(text) {
  return text.charAt(0).toUpperCase() + text.slice(1);
}

function nutsAndMore(chapter) {
  if (!chapter.extra) return chapter.nut;
  return chapter.nut === 'None' ? capitalized(chapter.extra) : `${chapter.nut}, ${chapter.extra}`;
}

function showChapterNeeds(chapter) {
  const facts = byId('card-facts');
  const severalPlates = chapter.plate.indexOf(' and ') >= 0;
  facts.innerHTML = '';
  [
    ['Print', chapter.plate ? `${severalPlates ? 'Plates' : 'Plate'} ${chapter.plate}` : 'Nothing'],
    ['Heat inserts', chapter.ins],
    ['Screws', chapter.scr],
    ['Nuts and more', nutsAndMore(chapter)],
  ].forEach(([name, value]) => {
    if (/^None$/.test(value)) return;
    const term = document.createElement('dt');
    const detail = document.createElement('dd');
    term.textContent = name;
    detail.textContent = value;
    facts.append(term, detail);
  });
  byId('card-about').innerHTML = chapter.opt || chapter.note;
  byId('card-needs').open = false;
  byId('card-needs-summary').textContent = chapter.opt || chapter.note
    ? 'About this part, plates and screws'
    : 'Plates, screws and nuts for this part';
}

function cardHeading(index) {
  const entry = timeline[index];
  const optionalCount = OPTIONAL_STEP_COUNT ? ` + ${OPTIONAL_STEP_COUNT} optional` : '';
  if (entry.kind === 'start') return { count: `${STEP_COUNT} steps${optionalCount}`, chapter: 'Start' };
  if (entry.kind === 'end') return { count: 'Built', chapter: 'Done' };
  const chapter = entry.chapter;
  return {
    count: isOptional(entry)
      ? `Optional step ${index - STEP_COUNT} of ${OPTIONAL_STEP_COUNT}`
      : `Step ${index} of ${STEP_COUNT}`,
    chapter: `${chapter.name} · step ${entry.stepNumber + 1} of ${chapter.steps.length}`,
  };
}

function showCardText(index) {
  const entry = timeline[index];
  const chapter = isStep(entry) ? entry.chapter : null;
  const heading = cardHeading(index);
  byId('step-count').textContent = heading.count;
  byId('card-chapter').textContent = heading.chapter;
  byId('card-title').textContent = entry.title;
  fillList(byId('card-lines'), entry.text);
  fillList(byId('card-tips'), entry.tips || '');
  byId('card-more').innerHTML = entry.more || '';
  byId('card-more').hidden = !entry.more;
  byId('card-warning').textContent = entry.warning || '';
  byId('card-warning').hidden = !entry.warning;
  byId('card-needs').hidden = !chapter;
  if (chapter) showChapterNeeds(chapter);
}

function markMenu(index) {
  const entry = timeline[index];
  menuRows.forEach((row, rowIndex) => {
    row.classList.toggle('current', rowIndex === index);
    row.classList.toggle('done', rowIndex < index);
    if (rowIndex === index) row.setAttribute('aria-current', 'step');
    else row.removeAttribute('aria-current');
  });
  document.querySelectorAll('.chapter').forEach((group) => {
    const open = isStep(entry) && group.dataset.id === entry.chapterId;
    group.classList.toggle('open', open);
    group.classList.toggle('done', guide.order.indexOf(group.dataset.id) < chapterNumberAt(entry));
    group.firstChild.setAttribute('aria-expanded', open);
  });
}

function scrollMenuTo(row) {
  if (!row.offsetParent) return;
  const menu = byId('menu');
  const fromTop = row.getBoundingClientRect().top - menu.getBoundingClientRect().top;
  const inView = fromTop >= 40 && fromTop <= menu.clientHeight - 60;
  if (!inView) menu.scrollTop += fromTop - menu.clientHeight * 0.4;
}

function showCard(index) {
  showCardText(index);
  openOptionalSectionFor(index);
  markMenu(index);
  scrollMenuTo(menuRows[index]);
  byId('card').scrollTop = 0;
  byId('previous').disabled = index === 0;
  byId('next').disabled = index === LAST;
}

// The progress bar has a piece for the start, one for each chapter as wide as its steps, and one for the end.
function buildProgressBar() {
  const pieces = [['Start', 1]];
  guide.order.forEach((chapterId) => {
    const chapter = guide.scenes[chapterId];
    pieces.push([chapter.name, chapter.steps.length, chapter.opt]);
  });
  pieces.push([guide.page.finished, 1]);
  pieces.forEach(([name, entryCount, optional]) => {
    const piece = document.createElement('span');
    piece.classList.toggle('optional', Boolean(optional));
    piece.style.flexGrow = entryCount;
    piece.title = name;
    piece.appendChild(document.createElement('i'));
    piece.dataset.entries = entryCount;
    byId('chapter-bars').appendChild(piece);
  });
}

function showProgress() {
  const time = playback.time;
  let before = 0;
  Array.from(byId('chapter-bars').children).forEach((piece) => {
    const entryCount = Number(piece.dataset.entries);
    let filled = clamp((time - before) / entryCount, 0, 1);
    if (before + entryCount === timeline.length && time >= LAST) filled = 1;
    piece.firstChild.style.width = `${(filled * 100).toFixed(1)}%`;
    before += entryCount;
  });
  const scrubber = byId('scrubber');
  const scrubbing = document.activeElement === scrubber && !playback.playing && playback.goal === null;
  if (!scrubbing) scrubber.value = time;
  scrubber.setAttribute('aria-valuetext', timeline[Math.floor(Math.min(LAST, time))].title);
  const playingBuild = playback.playing && playback.stopAt === null;
  byId('play').classList.toggle('playing', playingBuild);
  byId('play').setAttribute('aria-label', playingBuild ? 'Pause' : 'Play the build');
  byId('procedure-play').textContent = playback.playing ? 'Pause' : 'Play';
}

// ---- Controls: playing, the scrubber, the view's buttons, the moving car's sliders and the keyboard

const ZOOM_STEP = 1.3;
const ZOOM_PER_WHEEL_UNIT = 0.0011;
const CLOSEST_ZOOM = 9;
const WIDEST_ZOOM = 0.35;
const NEARLY_AT_THE_END = timeline.length - 1.01; // playing from here starts the build again

function shownEntryIndex() {
  return Math.floor(playback.time);
}

function zoomView(factor) {
  camera.byHand.zoom = clamp(camera.byHand.zoom * factor, WIDEST_ZOOM, CLOSEST_ZOOM);
  wake();
}

function replayStep() {
  const index = shownEntryIndex();
  if (!isStep(timeline[index])) return;
  playback.goal = null;
  playback.time = index + STEP_BEGUN;
  playStepOnce(index);
  wake();
}

function togglePlayingTheBuild() {
  playback.goal = null;
  if (playback.playing && playback.stopAt === null) {
    playback.playing = false;
  } else {
    if (playback.time >= NEARLY_AT_THE_END) playback.time = 0;
    playback.playing = true;
    playback.stopAt = null;
  }
  wake();
}

function scrubTo(time) {
  stopPlayback();
  playback.time = time;
  wake();
}

function wirePlaybackControls() {
  const scrubber = byId('scrubber');
  byId('previous').onclick = () => goTo(neighborOf(shownEntryIndex(), -1));
  byId('next').onclick = () => goTo(neighborOf(shownEntryIndex(), 1));
  byId('replay').onclick = replayStep;
  byId('play').onclick = togglePlayingTheBuild;
  scrubber.max = LAST;
  scrubber.oninput = () => scrubTo(Number(scrubber.value));
  scrubber.onchange = () => history.replaceState(null, '', `#${hashOf(shownEntryIndex())}`);
}

function wireViewControls() {
  byId('zoom-in').onclick = () => zoomView(ZOOM_STEP);
  byId('zoom-out').onclick = () => zoomView(1 / ZOOM_STEP);
  byId('reset-view').onclick = resetView;
  byId('keep-angle').onchange = (event) => {
    camera.keepAngle = event.target.checked;
  };
  byId('show-labels').onchange = (event) => {
    labelsOn = event.target.checked;
    wake();
  };
  document.querySelectorAll('[name=rest]').forEach((choice) => {
    choice.onchange = () => {
      restOfCar = choice.value;
      listBoughtParts();
      wake();
    };
  });
}

// The middle is easy to miss by hand, so a slider near it goes there.
function snapToMiddle(slider) {
  if (Math.abs(slider.value) < SLIDER_SNAPS_TO_MIDDLE) slider.value = 0;
  return Number(slider.value);
}

function wireCarControls() {
  if (!guide.sus) return;
  const steer = byId('steer');
  const suspension = byId('suspension');
  suspension.min = guide.sus.lo;
  suspension.max = guide.sus.hi;
  suspension.value = 0;
  steer.oninput = () => {
    car.steeringReturns = false;
    car.steerDegrees = snapToMiddle(steer);
    wake();
  };
  suspension.oninput = () => {
    car.travelMm = snapToMiddle(suspension);
    showTravelReading();
    wake();
  };
  byId('see-through').onchange = (event) => {
    car.seeThrough = event.target.checked;
    wake();
  };
  byId('spin').onclick = () => {
    playback.playing = false;
    setSpinning(!car.spinning);
  };
}

// The crash that is chosen below the finished car, or none.
function chooseCrash(scene) {
  straightenCar();
  playback.playing = false;
  crash.scene = scene;
  if (scene) {
    const atHit = placeInProcedure(scene.car, { t: scene.hit, r: null }, scene.hitAt, NO_TURN.t);
    scene.tip = atHit.t;
    replayCrash();
  }
  aimCameraAt(shown.index);
  makeLabels(timeline[shown.index]);
  showCrashControls();
  wake();
}

function replayCrash() {
  crash.seconds = reducedMotion ? crash.scene.len : 0;
  crash.playing = !reducedMotion;
  wake();
}

function showCrashControls() {
  const chosen = guide.crash.indexOf(crash.scene);
  byId('car-controls').classList.toggle('crashing', chosen >= 0);
  byId('crash-choice').value = chosen;
}

// The speed until the hit, then the push. A falling car gets faster evenly.
function crashReading() {
  const { test, hitAt } = crash.scene;
  if (crashHasHit()) return test.push;
  const kmh = test.kmh * (test.falls ? crash.seconds / hitAt : 1);
  return `${test.drop ? `${test.drop} · ` : ''}${kmh.toFixed(0)} km/h`;
}

function showCrashReading() {
  byId('crash-reading').textContent = crashReading();
  const slider = byId('crash-slider');
  if (document.activeElement !== slider || crash.playing) slider.value = crash.seconds / crash.scene.len;
}

function wireCrashControls() {
  const choice = byId('crash-choice');
  guide.crash.forEach((scene, number) => choice.add(new Option(scene.name, number)));
  choice.onchange = () => chooseCrash(guide.crash[choice.value] || null);
  byId('crash-replay').onclick = replayCrash;
  byId('crash-slider').oninput = (event) => {
    crash.playing = false;
    crash.seconds = event.target.value * crash.scene.len;
    wake();
  };
}

// A played step: its phase and reading in words, a slider to move through it by hand,
// and a button to stop and start it.
function showProcedureReading(procedure) {
  const seconds = shown.seconds;
  let phase = 0;
  procedure.caps.forEach(([fromSeconds], number) => {
    if (seconds >= fromSeconds) phase = number;
  });
  const phaseText = `${phase + 1} of ${procedure.caps.length} · ${procedure.caps[phase][1]}`;
  const reading = procedure.read;
  const gaugeText = reading ? `${reading.label} ${valueAlong(reading.k, seconds).toFixed(1)}${reading.unit}` : '';
  const slider = byId('procedure-slider');
  if (byId('procedure-phase').textContent !== phaseText) byId('procedure-phase').textContent = phaseText;
  if (byId('procedure-gauge').textContent !== gaugeText) byId('procedure-gauge').textContent = gaugeText;
  byId('procedure-gauge').hidden = !gaugeText;
  if (document.activeElement !== slider || playback.playing) slider.value = seconds / procedure.len;
}

function toggleProcedure() {
  const NEARLY_DONE = 0.96;
  playback.goal = null;
  if (playback.playing) {
    playback.playing = false;
  } else {
    if (playback.time - shown.index >= NEARLY_DONE) playback.time = shown.index + STEP_BEGUN;
    playStepOnce(shown.index);
  }
  wake();
}

function wireProcedureControls() {
  const slider = byId('procedure-slider');
  slider.oninput = () => scrubTo(shown.index + slider.value * STEP_DONE);
  byId('procedure-play').onclick = toggleProcedure;
}

// ---- Skimming with the arrow keys: a press moves a few frames, a held key runs on, faster and faster

const SECONDS_PER_PRESS = 0.15;
const HELD_AFTER_SECONDS = 0.25;
const SLOWEST_SKIM = 1.5; // times the speed the animation plays at
const FASTEST_SKIM = 8;
const FASTEST_AFTER_SECONDS = 2.5;
const skim = { key: null, direction: 0, heldFor: 0 };

// At the end of a step this leads into the next one, at its beginning into the one before.
function moveBySeconds(seconds) {
  const direction = Math.sign(seconds);
  const index = shownEntryIndex();
  const procedure = procedureAt(playback.time);
  const share = playback.time - index + seconds / (procedure ? procedure.len : STEP_SECONDS);
  const leaves = !isStep(timeline[index]) || (direction > 0 ? share > STEP_DONE : share < STEP_BEGUN);
  if (!leaves) {
    scrubTo(index + share);
    return;
  }
  const neighbor = clamp(neighborOf(index, direction), 0, LAST);
  if (neighbor === index) return;
  const enteredAt = direction > 0 ? STEP_BEGUN : STEP_DONE;
  scrubTo(neighbor + (isStep(timeline[neighbor]) ? enteredAt : 0));
  history.replaceState(null, '', `#${hashOf(neighbor)}`);
}

function skimOn(dt) {
  skim.heldFor += dt;
  if (skim.heldFor < HELD_AFTER_SECONDS) return;
  const ramp = Math.min(1, (skim.heldFor - HELD_AFTER_SECONDS) / FASTEST_AFTER_SECONDS);
  moveBySeconds(skim.direction * dt * (SLOWEST_SKIM + (FASTEST_SKIM - SLOWEST_SKIM) * ramp));
}

function showHeldKey() {
  document.querySelectorAll('[data-skim]').forEach((button) => button.classList.toggle('held', button.dataset.skim === skim.key));
}

function startSkimming(key) {
  const direction = key === 'ArrowRight' ? 1 : -1;
  moveBySeconds(direction * SECONDS_PER_PRESS);
  Object.assign(skim, { key, direction, heldFor: 0 });
  showHeldKey();
  wake();
}

function stopSkimming() {
  skim.direction = 0;
  skim.key = null;
  showHeldKey();
}

// The two keys in the player bar work under a finger or the mouse as the real ones do.
function wireArrowKeys() {
  document.querySelectorAll('[data-skim]').forEach((button) => {
    button.onpointerdown = (event) => {
      if (event.button) return;
      button.setPointerCapture(event.pointerId);
      startSkimming(button.dataset.skim);
    };
    button.onpointerup = stopSkimming;
    button.onlostpointercapture = stopSkimming;
    button.oncontextmenu = (event) => event.preventDefault();
    // Enter and the space bar click without a pointer
    button.onclick = (event) => {
      if (event.detail === 0) moveBySeconds((button.dataset.skim === 'ArrowRight' ? 1 : -1) * SECONDS_PER_PRESS);
    };
  });
  addEventListener('blur', stopSkimming);
  document.addEventListener('keyup', onKeyUp);
}

function onArrowKey(event) {
  event.preventDefault();
  if (event.target.matches('input[type=range]')) event.target.blur(); // a slider in use would not follow
  if (event.shiftKey) goTo(neighborOf(shownEntryIndex(), event.key === 'ArrowRight' ? 1 : -1));
  else if (!event.repeat) startSkimming(event.key);
}

function onKeyUp(event) {
  if (event.key === skim.key) stopSkimming();
}

function onKeyDown(event) {
  if (event.key !== skim.key) stopSkimming();
  if (event.metaKey || event.ctrlKey || event.altKey) return;
  if (event.key === 'Escape' && clickedPart && !byId('viewer').open) {
    letGoOfPart();
    return;
  }
  const ownsArrows = event.target.matches('select, textarea, input:not([type=checkbox], #scrubber, #procedure-slider)');
  if (ownsArrows || document.body.dataset.page !== 'guide') return;
  if (event.key === 'ArrowRight' || event.key === 'ArrowLeft') {
    onArrowKey(event);
  } else if (event.key === ' ' && !event.target.matches('button, input')) {
    event.preventDefault();
    byId('play').click();
  }
}

// ---- The pointer in the picture: turning, panning and zooming the view, pulling a wheel, clicking a part

// A press that moves no more than this many pixels (a finger is less steady than a mouse) and ends within
// CLICK_WITHIN_MS is a click, not a turn of the view.
const CLICK_SLIP_PIXELS = { mouse: 6, pen: 8, touch: 12 };
const CLICK_WITHIN_MS = 600;
const DEGREES_PER_PIXEL = 0.45;
const STEER_DEGREES_PER_PIXEL = 0.16;
const WHEEL_RADIANS_PER_PIXEL = 0.035;
const WHEEL_GRAB_MM = 72;
const SHORTEST_PINCH_PIXELS = 20;
const RIGHT_BUTTON = 2;

const grabArea = byId('grab-area');
const pointers = {}; // where each pointer that is down was last seen
let dragging = null; // while a pointer is down: {pan}
let press = null; // a press that may still become a click
let pulledWheel = null;

// Which wheel lies under the pointer: the nearest one to the camera, with whether it is a front wheel.
function wheelAt(clientX, clientY) {
  if (!shown.carMoves || crash.scene) return null;
  const box = byId('stage').getBoundingClientRect();
  let best = null;
  movingTires().forEach((tire) => {
    const middle = tireMiddle(tire);
    const onScreen = toScreen(add(middle, [0, 0, car.bodyLift]), box.width, box.height);
    const pixelsAway = Math.hypot(onScreen[0] - (clientX - box.left), onScreen[1] - (clientY - box.top));
    const nearness = dot(middle, shown.lens.eye);
    if (pixelsAway < WHEEL_GRAB_MM / shown.lens.mmPerPixel && (!best || nearness > best.nearness)) {
      best = { nearness, front: Boolean(tire.mv) && tire.mv.charAt(0) === FRONT_HUB_GROUPS };
    }
  });
  return best;
}

function panView(pixelsRight, pixelsDown) {
  const { axes, mmPerPixel } = shown.lens;
  const sideways = addScaled(camera.byHand.pan, axes.right, -pixelsRight * mmPerPixel);
  camera.byHand.pan = addScaled(sideways, axes.up, pixelsDown * mmPerPixel);
}

function turnView(pixelsRight, pixelsDown) {
  const byHand = camera.byHand;
  const aimElevation = camera.aim.elevation;
  const way = isTurnedOver(aimElevation) ? -1 : 1;
  byHand.azimuth -= way * pixelsRight * DEGREES_PER_PIXEL;
  byHand.elevation = withinReach(aimElevation + byHand.elevation + pixelsDown * DEGREES_PER_PIXEL, aimElevation) - aimElevation;
}

// Sideways steers a front wheel, up and down turns the drive train.
// The signs make the wheel follow the hand from whichever side the car is seen.
function pullWheel(pixelsRight, pixelsDown) {
  if (pulledWheel.front) {
    pulledWheel.steered = true;
    const steerSign = shown.lens.axes.right[0] < 0 ? -1 : 1;
    const steer = car.steerDegrees + pixelsRight * STEER_DEGREES_PER_PIXEL * steerSign;
    car.steerDegrees = clamp(steer, -MAX_STEER_DEGREES, MAX_STEER_DEGREES);
    byId('steer').value = car.steerDegrees;
  }
  const rollSign = shown.lens.eye[1] < 0 ? 1 : -1;
  car.motorTurn -= pixelsDown * WHEEL_RADIANS_PER_PIXEL * rollSign * -1;
}

function pinch(event, last) {
  const ids = Object.keys(pointers);
  const other = pointers[ids[0] === String(event.pointerId) ? ids[1] : ids[0]];
  const spreadBefore = Math.hypot(last[0] - other[0], last[1] - other[1]);
  const spreadNow = Math.hypot(event.clientX - other[0], event.clientY - other[1]);
  zoomView(spreadNow / Math.max(SHORTEST_PINCH_PIXELS, spreadBefore));
  panView((event.clientX - last[0]) / 2, (event.clientY - last[1]) / 2);
}

function onPointerDown(event) {
  pointers[event.pointerId] = [event.clientX, event.clientY];
  const onlyPointer = Object.keys(pointers).length === 1;
  press = null;
  if (onlyPointer && event.button === 0) {
    const slip = CLICK_SLIP_PIXELS[event.pointerType] || CLICK_SLIP_PIXELS.mouse;
    press = { x: event.clientX, y: event.clientY, at: event.timeStamp, slip };
  }
  grabArea.setPointerCapture(event.pointerId);
  pulledWheel = event.button === 0 && !event.shiftKey ? wheelAt(event.clientX, event.clientY) : null;
  if (pulledWheel) {
    setSpinning(false);
    car.steeringReturns = false;
  }
  dragging = { pan: event.button === RIGHT_BUTTON || event.shiftKey };
  if (playback.playing && playback.stopAt === null) playback.playing = false;
  wake();
}

function onPointerMove(event) {
  const last = pointers[event.pointerId];
  if (!last) return;
  if (press && Math.hypot(event.clientX - press.x, event.clientY - press.y) > press.slip) press = null;
  const pixelsRight = event.clientX - last[0];
  const pixelsDown = event.clientY - last[1];
  if (Object.keys(pointers).length > 1) pinch(event, last);
  else if (pulledWheel) pullWheel(pixelsRight, pixelsDown);
  else if (dragging.pan) panView(pixelsRight, pixelsDown);
  else turnView(pixelsRight, pixelsDown);
  pointers[event.pointerId] = [event.clientX, event.clientY];
  wake();
}

function onPointerUp(event) {
  delete pointers[event.pointerId];
  if (!Object.keys(pointers).length) {
    dragging = null;
    if (pulledWheel && pulledWheel.steered) car.steeringReturns = car.steerDegrees !== 0;
    pulledWheel = null;
  }
  const clicked = event.type === 'pointerup' && press && event.timeStamp - press.at < CLICK_WITHIN_MS;
  if (clicked) clickPicture(event.clientX, event.clientY);
  press = null;
}

function onWheel(event) {
  event.preventDefault();
  zoomView(Math.exp(-event.deltaY * ZOOM_PER_WHEEL_UNIT));
}

function wirePointer() {
  grabArea.addEventListener('pointerdown', onPointerDown);
  grabArea.addEventListener('pointermove', onPointerMove);
  grabArea.addEventListener('pointerup', onPointerUp);
  grabArea.addEventListener('pointercancel', onPointerUp);
  grabArea.addEventListener('contextmenu', (event) => event.preventDefault());
  grabArea.addEventListener('wheel', onWheel, { passive: false });
}

// ---- Pages and links
// An address without a name asks which guide to open. #guide opens this one where it was left;
// #rail opens the rail's first step and #rail-3 its third; #end the finished car; #list and the others a written
// page; #plate-15 a row of Print files (#plate-15-16 two rows); #part-… a row of the parts list.

function rowsNamedBy(hash) {
  const partRow = /^part-/.test(hash) && byId(hash);
  if (partRow) return [partRow];
  if (!/^plate(-\d+)+$/.test(hash)) return [];
  const plateNumbers = hash.split('-').slice(1);
  return plateNumbers.map((number) => byId(`plate-${number}`)).filter(Boolean);
}

function pageNamedBy(hash, rows) {
  if (!hash) return 'choose';
  if (rows.length) return /^part-/.test(hash) ? 'list' : 'files';
  if (/^wiring-(car|remote)$/.test(hash)) return 'wiring';
  const named = byId(hash);
  const page = named && named.closest('.page');
  return page ? page.id : 'guide';
}

function showPage(page) {
  document.body.dataset.page = page;
  document.querySelectorAll('header a[data-pages]').forEach((link) => {
    link.classList.toggle('current', link.dataset.pages.split(' ').includes(page));
  });
  // the other guide opens on the same view
  document.querySelectorAll('#guide-switch a:not(.current)').forEach((link) => {
    if (page === 'guide' || page === 'files') link.hash = page;
  });
  document.querySelectorAll('.page').forEach((section) => {
    section.hidden = section.id !== page;
  });
}

function goToStepNamedBy(hash) {
  const named = /^([a-z]+)(?:-(\d+))?$/.exec(hash);
  if (hash === 'end') {
    goTo(LAST, true);
  } else if (hash === 'start') {
    goTo(0, true);
  } else if (named && firstEntryOf[named[1]] !== undefined) {
    const stepNumber = named[2] ? named[2] - 1 : 0;
    goTo(Math.min(firstEntryOf[named[1]] + stepNumber, LAST), true);
  }
}

function showWhatTheAddressNames() {
  const hash = location.hash.slice(1);
  const rows = rowsNamedBy(hash);
  const page = pageNamedBy(hash, rows);
  if (byId('viewer').open) byId('viewer').close();
  letGoOfPart();
  showPage(page);
  document.querySelectorAll('tr.highlighted').forEach((row) => row.classList.remove('highlighted'));
  if (page === 'guide') {
    goToStepNamedBy(hash);
    wake();
  } else if (rows.length) {
    rows.forEach((row) => {
      const closedSection = row.closest('details');
      if (closedSection) closedSection.open = true;
      row.classList.add('highlighted');
    });
    rows[0].scrollIntoView({ block: 'center' });
  } else if (hash && hash !== page) {
    byId(hash).scrollIntoView();
  } else {
    scrollTo(0, 0);
  }
  if (page === 'acc') drawAccessoryPictures();
  if (/^wiring-/.test(hash)) showWiringOf(hash.replace('wiring-', ''));
}

// ---- The chosen part
// Any part is chosen by clicking it in the picture, a bought one also by pressing its entry in the Bought parts
// list. Either way it gets an outline, and a small panel at the bottom gives its name, its links if it is bought,
// and a slider for how see-through it is.

const BUBBLE_FROM_EDGE = 12;
const SHORTEST_LIST = 120;

let chosenPart = null; // the row of the parts list that is chosen, by its id
let hoveredPart = null;
let clickedPart = null; // the key of the part that is clicked, bought or not

function boughtRow(id) {
  return guide.bought.find((row) => row.id === id) || null;
}

function openBoughtList(open) {
  const list = byId('bought-list');
  list.hidden = !open;
  byId('bought-button').setAttribute('aria-expanded', open);
  if (!open) {
    hoveredPart = null;
    return;
  }
  const room = byId('stage').getBoundingClientRect().bottom - list.getBoundingClientRect().top - 12;
  list.style.maxHeight = `${Math.max(SHORTEST_LIST, room)}px`;
}

function boughtListEntry(row) {
  const entry = document.createElement('button');
  entry.type = 'button';
  entry.textContent = row.name;
  entry.dataset.id = row.id;
  entry.onmouseenter = () => {
    hoveredPart = row.id;
    wake();
  };
  entry.onmouseleave = () => {
    hoveredPart = null;
    wake();
  };
  entry.onclick = () => {
    openBoughtList(false);
    chooseRow(row.id);
    if (chosenPart) byId('bubble-links').firstChild.focus();
    else byId('bought-button').focus();
  };
  return entry;
}

// The list names the bought parts that the picture shows now.
function listBoughtParts() {
  const inPicture = {};
  piecesToDraw(0).forEach((piece) => {
    if (piece.boughtRow) inPicture[piece.boughtRow] = true;
  });
  const rows = guide.bought.filter((row) => inPicture[row.id]);
  const list = byId('bought-list');
  byId('bought').hidden = !rows.length;
  list.textContent = '';
  hoveredPart = null;
  rows.forEach((row) => list.appendChild(boughtListEntry(row)));
  if (!rows.length) openBoughtList(false);
  if (chosenPart && !inPicture[chosenPart]) letGoOfPart();
  else markChosenInList();
}

function markChosenInList() {
  Array.from(byId('bought-list').children).forEach((entry) => {
    entry.setAttribute('aria-pressed', entry.dataset.id === chosenPart);
  });
}

function middleOnScreenDepth(piece) {
  return dot(add(rotate(piece.r, boxMiddle(guide.mesh[piece.mesh])), piece.t), shown.lens.eye);
}

// The piece of a row that is nearest the camera, for a part chosen from the list.
function nearestPieceOf(rowId) {
  return (shown.pieces || []).filter((piece) => piece.boughtRow === rowId)
    .reduce((best, piece) => (best && middleOnScreenDepth(best) >= middleOnScreenDepth(piece) ? best : piece), null);
}

function pieceOfClickedPart() {
  return (shown.pieces || []).find((piece) => piece.part === clickedPart) || null;
}

function linkTo(text, address, newTab) {
  const link = document.createElement('a');
  link.textContent = text;
  link.href = address;
  if (newTab) {
    link.target = '_blank';
    link.rel = 'noopener';
  }
  return link;
}

// The name of each mesh that a step labels, the shortest one, and of each kind of screw.
const nameOfMesh = {};
Object.values(guide.scenes).flatMap((scene) => scene.parts).filter((part) => part.lab).forEach((part) => {
  const known = nameOfMesh[part.m];
  if (!known || part.lab.length < known.length) nameOfMesh[part.m] = part.lab;
});

function nameOfPiece(piece) {
  const row = piece.boughtRow && boughtRow(piece.boughtRow);
  if (row) return row.name;
  const chapter = guide.scenes[guide.order[piece.chapter]];
  const name = piece.screw ? guide.names[piece.mesh] : nameOfMesh[piece.mesh];
  return capitalized(name || (chapter ? chapter.name : 'Part'));
}

function fillBubble(piece) {
  const links = byId('bubble-links');
  const row = piece.boughtRow && boughtRow(piece.boughtRow);
  byId('bubble-name').textContent = nameOfPiece(piece);
  links.textContent = '';
  links.hidden = !row;
  if (!row) return;
  links.append(linkTo('Parts List', `#${row.id}`));
  row.links.forEach(([shop, address]) => links.append(linkTo(shop, address, true)));
}

// The slider and the button of the bubble, as the clicked part is drawn now.
function showPartControls() {
  const piece = clickedPart && pieceOfClickedPart();
  byId('part-controls').hidden = !piece || Boolean(crash.scene);
  if (!piece) return;
  const set = transparencyOf[clickedPart];
  const transparency = set === undefined ? 1 - piece.opacity : set;
  byId('part-transparency').value = Math.round(transparency * 100);
  byId('part-transparency-reading').textContent = `${Math.round(transparency * 100)} %`;
  byId('hide-part').textContent = transparency === 1 ? 'Show' : 'Hide';
}

function setClickedTransparency(transparency) {
  setTransparency(clickedPart, transparency);
  showPartControls();
}

function letGoOfPart() {
  const bubble = byId('bubble');
  const focusWasInBubble = bubble.contains(document.activeElement);
  [chosenPart, clickedPart] = [null, null];
  bubble.hidden = true;
  if (focusWasInBubble && !byId('bought').hidden) byId('bought-button').focus();
  markChosenInList();
  wake();
}

function choosePiece(piece) {
  chosenPart = piece.boughtRow || null;
  clickedPart = piece.part;
  fillBubble(piece);
  byId('bubble').hidden = false;
  showPartControls();
  placeBubble();
  markChosenInList();
  wake();
}

function chooseRow(rowId) {
  const piece = nearestPieceOf(rowId);
  if (piece) choosePiece(piece);
}

// The bubble stands at the bottom of the picture, above the bars of controls there. It goes with its part.
function placeBubble() {
  if (!clickedPart) return;
  if (!pieceOfClickedPart()) {
    letGoOfPart();
    return;
  }
  const bars = barsAtTheBottom();
  const height = byId('stage').clientHeight;
  const lowest = bars.reduce((top, bar) => Math.min(top, bar.offsetTop), height);
  byId('bubble').style.bottom = `${height - lowest + BUBBLE_FROM_EDGE}px`;
}

function wirePartControls() {
  byId('part-transparency').oninput = (event) => setClickedTransparency(event.target.value / 100);
  byId('hide-part').onclick = () => setClickedTransparency(transparencyOf[clickedPart] === 1 ? null : 1);
  byId('show-all-parts').onclick = showAllParts;
}

function wireBoughtParts() {
  wirePartControls();
  byId('bought-button').onclick = () => openBoughtList(byId('bought-list').hidden);
  byId('bought').addEventListener('keydown', (event) => {
    if (event.key !== 'Escape' || byId('bought-list').hidden) return;
    event.stopPropagation();
    openBoughtList(false);
    byId('bought-button').focus();
  });
}

// ---- Which part a click in the picture lands on

const CLICKABLE_FROM_OPACITY = 0.5;
const cornersOfMesh = {}; // the stored corners of each mesh that a ray has been tried against

function rayThrough(clientX, clientY) {
  const box = byId('stage').getBoundingClientRect();
  const { toCamera, right, up } = shown.lens.axes;
  const across = ((((clientX - box.left) / box.width) * 2 - 1) * box.width) / box.height / FOCAL;
  const upward = (1 - ((clientY - box.top) / box.height) * 2) / FOCAL;
  const awayFromCamera = [-toCamera[0], -toCamera[1], -toCamera[2]];
  return {
    from: add(shown.lens.position, [0, 0, car.bodyLift]),
    along: addScaled(addScaled(awayFromCamera, right, across), up, upward),
  };
}

// The ray in a mesh's stored numbers, so that no corner of the mesh has to be moved.
function rayInStoredNumbers(piece, ray) {
  const mesh = guide.mesh[piece.mesh];
  const back = transposed(piece.r || IDENTITY);
  return {
    from: subtract(rotate(back, subtract(ray.from, piece.t)), mesh.lo).map((value) => value / mesh.s),
    along: rotate(back, ray.along).map((value) => value / mesh.s),
  };
}

function missesBox(mesh, ray) {
  let near = 0;
  let far = 1e30;
  for (const axis of AXES) {
    const top = (mesh.hi[axis] - mesh.lo[axis]) / mesh.s;
    if (Math.abs(ray.along[axis]) < 1e-12) {
      if (ray.from[axis] < 0 || ray.from[axis] > top) return true;
    } else {
      const atLow = -ray.from[axis] / ray.along[axis];
      const atHigh = (top - ray.from[axis]) / ray.along[axis];
      near = Math.max(near, Math.min(atLow, atHigh));
      far = Math.min(far, Math.max(atLow, atHigh));
    }
  }
  return near > far;
}

// How far along the ray the nearest triangle is met, in the ray's own lengths. This is Möller and Trumbore's
// test with their names: p is the ray's way crossed with the second edge, q the way to the ray's start crossed
// with the first. Written out in plain numbers because it runs for every triangle of every piece under a click.
function nearestTriangleAlong(corners, ray) {
  const [fromX, fromY, fromZ] = ray.from;
  const [alongX, alongY, alongZ] = ray.along;
  let nearest = Infinity;
  for (let n = 0; n < corners.length; n += 9) {
    const cornerX = corners[n];
    const cornerY = corners[n + 1];
    const cornerZ = corners[n + 2];
    const edge1X = corners[n + 3] - cornerX;
    const edge1Y = corners[n + 4] - cornerY;
    const edge1Z = corners[n + 5] - cornerZ;
    const edge2X = corners[n + 6] - cornerX;
    const edge2Y = corners[n + 7] - cornerY;
    const edge2Z = corners[n + 8] - cornerZ;
    const pX = alongY * edge2Z - alongZ * edge2Y;
    const pY = alongZ * edge2X - alongX * edge2Z;
    const pZ = alongX * edge2Y - alongY * edge2X;
    const determinant = edge1X * pX + edge1Y * pY + edge1Z * pZ;
    if (determinant > -1e-9 && determinant < 1e-9) continue;
    const toFromX = fromX - cornerX;
    const toFromY = fromY - cornerY;
    const toFromZ = fromZ - cornerZ;
    const share1 = (toFromX * pX + toFromY * pY + toFromZ * pZ) / determinant;
    if (share1 < 0 || share1 > 1) continue;
    const qX = toFromY * edge1Z - toFromZ * edge1Y;
    const qY = toFromZ * edge1X - toFromX * edge1Z;
    const qZ = toFromX * edge1Y - toFromY * edge1X;
    const share2 = (alongX * qX + alongY * qY + alongZ * qZ) / determinant;
    if (share2 < 0 || share1 + share2 > 1) continue;
    const distance = (edge2X * qX + edge2Y * qY + edge2Z * qZ) / determinant;
    if (distance > 0 && distance < nearest) nearest = distance;
  }
  return nearest;
}

function distanceAlongRay(piece, ray) {
  const mesh = guide.mesh[piece.mesh];
  const stored = rayInStoredNumbers(piece, ray);
  if (missesBox(mesh, stored)) return Infinity;
  if (!cornersOfMesh[piece.mesh]) cornersOfMesh[piece.mesh] = new Uint16Array(bytesOf(mesh.p));
  return nearestTriangleAlong(cornersOfMesh[piece.mesh], stored);
}

// The piece under a click. A click goes through what is less than half solid to what is behind it, but a faint
// bought part can be clicked in front of a solid one.
function pieceAt(clientX, clientY) {
  const ray = rayThrough(clientX, clientY);
  const nearest = { solid: [Infinity, null], bought: [Infinity, null], faint: [Infinity, null] };
  (shown.pieces || []).filter((piece) => !piece.hidden).forEach((piece) => {
    const distance = distanceAlongRay(piece, ray);
    const kind = piece.opacity >= CLICKABLE_FROM_OPACITY ? 'solid' : (piece.boughtRow && piece.ghost && 'bought') || 'faint';
    if (distance < nearest[kind][0]) nearest[kind] = [distance, piece];
  });
  const { solid, bought, faint } = nearest;
  const [, piece] = [bought[0] < solid[0] ? bought : solid, faint].find(([, found]) => found) || [];
  return piece || null;
}

// A click in the picture chooses the part under it. A click on nothing lets go of the chosen part. Either way the
// list closes, so it does not cover the car.
function clickPicture(clientX, clientY) {
  const piece = pieceAt(clientX, clientY);
  openBoughtList(false);
  if (piece) choosePiece(piece);
  else letGoOfPart();
}

// ---- Colors: ready-made designs, and a color and a finish for each printed part. Only a guide with paint has
// it. What was chosen is kept in the browser.

const PAINT_KEPT_AS = 'remote-colors';
// the share of the picture that the open panel covers
const COLORS_COVER_WIDTH = 0.36;
const COLORS_COVER_HEIGHT = 0.5;

const paint = { looks: {}, part: null }; // the look of each part by its id, and the part that the palette paints
const partOfMesh = {};

// The steps keep the colors that their words name, and that show the parts apart.
function paintOn(meshName) {
  return isStep(timeline[shown.index]) ? null : paint.looks[partOfMesh[meshName]];
}

function colorsOpen() {
  return Boolean(guide.paint) && !byId('colors-panel').hidden;
}

function besideColors(framing) {
  const { right, up } = cameraAxes(framing.azimuth, framing.elevation);
  if (matchMedia(PHONE_LAYOUT).matches) {
    const center = addScaled(framing.center, up, -framing.halfHeight * COLORS_COVER_HEIGHT);
    return { ...framing, center };
  }
  const halfWidth = framing.halfWidth / (1 - COLORS_COVER_WIDTH);
  return { ...framing, halfWidth, center: addScaled(framing.center, right, halfWidth * COLORS_COVER_WIDTH) };
}

function keptLooks() {
  const looks = { ...guide.paint.designs[0].looks };
  try {
    const kept = JSON.parse(localStorage.getItem(PAINT_KEPT_AS)) || {};
    Object.keys(looks).forEach((id) => {
      const [color, finish] = kept[id] || [];
      if (/^#[0-9a-f]{6}$/i.test(color) && FINISH_NUMBER[finish]) looks[id] = [color, finish];
    });
  } catch (error) {
    // a browser that keeps nothing shows the first design
  }
  return looks;
}

function paintWith(looks) {
  paint.looks = looks;
  try {
    localStorage.setItem(PAINT_KEPT_AS, JSON.stringify(looks));
  } catch (error) {
    // the colors still hold until the page is closed
  }
  showPaint();
  wake();
}

function paintPart(color, finish) {
  paintWith({ ...paint.looks, [paint.part]: [color, finish] });
}

function swatch(color, finish) {
  const dot = document.createElement('i');
  dot.className = `swatch ${finish || ''}`;
  dot.style.setProperty('--swatch', color);
  return dot;
}

function buttonWith(content, onclick) {
  const button = document.createElement('button');
  button.type = 'button';
  button.append(...content);
  button.onclick = onclick;
  return button;
}

function designButton(design) {
  const strip = document.createElement('span');
  strip.append(...['front', 'grips', 'panel', 'band', 'pixels1'].map((id) => swatch(...design.looks[id])));
  return buttonWith([strip, design.name], () => paintWith({ ...design.looks }));
}

function paletteButton([name, color]) {
  const button = buttonWith([swatch(color)], () => paintPart(color, paint.looks[paint.part][1]));
  button.title = name;
  button.setAttribute('aria-label', name);
  return button;
}

function showPaint() {
  const [chosenColor, chosenFinish] = paint.looks[paint.part];
  const sameLooks = (looks) => Object.keys(looks).every((id) => String(looks[id]) === String(paint.looks[id]));
  guide.paint.designs.forEach((design, number) => {
    byId('color-designs').children[number].setAttribute('aria-pressed', sameLooks(design.looks));
  });
  guide.paint.palette.forEach(([, color], number) => {
    byId('color-palette').children[number].setAttribute('aria-pressed', color === chosenColor);
  });
  byId('any-color').value = chosenColor;
  document.querySelectorAll('[name=finish]').forEach((choice) => {
    choice.checked = choice.value === chosenFinish;
  });
}

function openColors(open) {
  if (open) {
    stopPlayback(); // straight to the finished remote: a run through the steps would close the panel again
    playback.time = LAST;
  }
  byId('colors-panel').hidden = !open;
  byId('colors-button').setAttribute('aria-expanded', open);
  if (open) {
    openBoughtList(false);
    letGoOfPart();
    byId('colors-panel').style.setProperty('--below-tools', `${byId('view-tools').offsetTop + byId('view-tools').offsetHeight + 6}px`);
  }
  if (shown.index === LAST) aimCameraAt(LAST);
  wake();
}

function wireColors() {
  if (!guide.paint) return;
  guide.paint.parts.forEach((part) => part.meshes.forEach((mesh) => {
    partOfMesh[mesh] = part.id;
  }));
  paint.part = guide.paint.parts[0].id;
  byId('color-designs').append(...guide.paint.designs.map(designButton));
  byId('color-part').append(...guide.paint.parts.map((part) => new Option(part.name, part.id)));
  byId('color-part').onchange = (event) => {
    paint.part = event.target.value;
    showPaint();
  };
  byId('color-palette').append(...guide.paint.palette.map(paletteButton));
  byId('any-color').oninput = (event) => paintPart(event.target.value, paint.looks[paint.part][1]);
  document.querySelectorAll('[name=finish]').forEach((choice) => {
    choice.onchange = () => paintPart(paint.looks[paint.part][0], choice.value);
  });
  byId('colors-button').hidden = false;
  byId('colors-button').onclick = () => openColors(!colorsOpen());
  byId('colors-close').onclick = () => openColors(false);
  paintWith(keptLooks());
}

// ---- Wiring: the car's or the remote's, and one part's wires at a time
// #wiring-car and #wiring-remote open one of the two.

function showWiringOf(key) {
  document.querySelectorAll('.wiring').forEach((wiring) => {
    wiring.hidden = wiring.id !== `wiring-${key}`;
  });
  document.querySelectorAll('[data-wiring]').forEach((button) => {
    button.setAttribute('aria-pressed', button.dataset.wiring === key);
  });
}

function showWiresOf(wiring, partId) {
  wiring.querySelectorAll('[data-wire]').forEach((button) => {
    button.setAttribute('aria-pressed', button.dataset.wire === partId);
  });
  wiring.querySelectorAll('[data-wired]').forEach((section) => {
    section.hidden = section.dataset.wired !== partId;
  });
  let inDiagram = false;
  wiring.querySelectorAll('[data-part]').forEach((group) => {
    const lit = group.dataset.part.split(' ').includes(partId);
    group.classList.toggle('lit', lit);
    inDiagram = inDiagram || lit;
  });
  wiring.querySelector('.wiring-diagram').classList.toggle('choosing', inDiagram);
  if (inDiagram) slideToLitWires(wiring.querySelector('.wiring-diagram'));
}

// On a phone the diagram is wider than the page.
function slideToLitWires(diagram) {
  const boxes = Array.from(diagram.querySelectorAll('.lit')).map((group) => group.getBoundingClientRect());
  const middle = (Math.min(...boxes.map((box) => box.left)) + Math.max(...boxes.map((box) => box.right))) / 2;
  const frame = diagram.getBoundingClientRect();
  diagram.scrollLeft += middle - (frame.left + frame.width / 2);
}

// A press in the diagram picks the part whose shape or wire it lands on; a press beside them shows all wires.
// data-part names one part or several, the one it stands for first. data-pick is the same for a shape that never fades.
function pickInDiagram(wiring, event) {
  const group = event.target.closest('[data-part], [data-pick]');
  showWiresOf(wiring, group ? (group.dataset.part || group.dataset.pick).split(' ')[0] : '');
}

// The wires are thin, so each gets an invisible wide one to press.
function widenWires(diagram) {
  diagram.querySelectorAll('[data-part] .wire').forEach((wire) => {
    const wide = wire.cloneNode();
    wide.setAttribute('class', 'wide-wire');
    wire.before(wide);
  });
}

function wireWiring() {
  document.querySelectorAll('[data-wiring]').forEach((button) => {
    button.onclick = () => showWiringOf(button.dataset.wiring);
  });
  document.querySelectorAll('.wiring').forEach((wiring) => {
    const buttons = Array.from(wiring.querySelectorAll('[data-wire]'));
    buttons.forEach((button) => {
      button.onclick = () => showWiresOf(wiring, button.dataset.wire);
    });
    const diagram = wiring.querySelector('.wiring-diagram');
    widenWires(diagram);
    diagram.onclick = (event) => pickInDiagram(wiring, event);
    wiring.querySelector('.wiring-next').onclick = () => {
      const shownNow = buttons.findIndex((button) => button.getAttribute('aria-pressed') === 'true');
      const next = buttons[(shownNow + 1) % buttons.length];
      showWiresOf(wiring, next.dataset.wire);
      next.scrollIntoView({ block: 'nearest', inline: 'nearest' });
    };
  });
  showWiringOf(document.querySelector('.wiring:not([hidden])').id.replace('wiring-', ''));
}

// ---- Links that open a print file in Bambu Studio
// Its own link types: one on a Mac, another on Windows and Linux. Phones and tablets have no Bambu Studio.

function showBambuStudioLinks() {
  const agent = navigator.userAgent;
  const onMac = /Mac/.test(agent);
  const handheld = /Android|iPhone|iPad/.test(agent) || (onMac && navigator.maxTouchPoints > 1);
  if (handheld) return;
  document.querySelectorAll('[data-bambu]').forEach((link) => {
    const file = encodeURIComponent(link.dataset.bambu);
    link.href = onMac ? `bambustudioopen://${file}` : `bambustudio://open?file=${file}`;
    link.hidden = false;
  });
  byId('bambu-note').hidden = false;
}

// ---- Accessories
// A card for each, with a picture drawn from its own meshes, and a viewer that turns it alone. Both draw on
// the guide's canvas, which moves into the viewer while that is open.

const CARD_PICTURE = { width: 400, height: 300, pixelRatio: 2 };
const CARD_PICTURE_MARGIN = 1.05;
const VIEWER_WIDEST_ZOOM = 0.5;
const VIEWER_DEGREES_PER_KEY = 10;
const VIEWER_TURN_OF_KEY = {
  ArrowLeft: [VIEWER_DEGREES_PER_KEY, 0],
  ArrowRight: [-VIEWER_DEGREES_PER_KEY, 0],
  ArrowUp: [0, VIEWER_DEGREES_PER_KEY],
  ArrowDown: [0, -VIEWER_DEGREES_PER_KEY],
};

const viewerStage = byId('viewer-stage');
const viewerPointers = {};
let viewed = null; // the accessory in the viewer, with the framing it is seen in: {accessory, framing, zoom}
let repaintAsked = false;
let cardPicturesDrawn = false;

function cornersOfAccessory(accessory) {
  let corners = [];
  accessory.parts.forEach((part) => {
    corners = corners.concat(boxCorners(part));
  });
  return corners;
}

function drawAccessory(accessory, framing, zoom, width, height, pixelRatio) {
  const lens = lensOf(framing, zoom, width, height);
  beginPicture(Math.round(width * pixelRatio), Math.round(height * pixelRatio), lens);
  accessory.parts.forEach((part) => drawMesh(part.m, colorOf(part.c), 1, part));
  accessory.hw.forEach((key) => {
    const hardware = guide.hw[key];
    const rotation = rotationFromUp(hardware.dir);
    const color = colorOf(guide.col[hardware.typ]);
    hardware.pos.forEach((place) => drawMesh(hardware.typ, color, 1, { t: place, r: rotation }));
  });
}

function accessoryCard(accessory, number) {
  const card = document.createElement('button');
  card.type = 'button';
  card.className = 'accessory-card';
  const picture = document.createElement('span');
  picture.className = 'accessory-picture';
  const image = document.createElement('img');
  image.alt = '';
  image.hidden = true;
  picture.appendChild(image);
  const name = document.createElement('b');
  const what = document.createElement('span');
  const facts = document.createElement('span');
  const plate = document.createElement('span');
  facts.className = 'dim';
  plate.className = 'dim';
  name.textContent = accessory.name;
  what.textContent = accessory.what;
  facts.textContent = accessory.facts;
  plate.textContent = accessory.plate;
  card.append(picture, name, what, facts, plate);
  card.onclick = () => openViewer(number);
  return card;
}

function buildAccessoryCards() {
  guide.acc.forEach((accessory, number) => {
    byId('accessory-cards').appendChild(accessoryCard(accessory, number));
  });
}

// Half the width and height a picture needs to hold the points. Those nearer the camera look larger,
// so the flat measure is grown until they fit.
function snugSize(points, frame, azimuth, elevation, aspect) {
  const axes = cameraAxes(azimuth, elevation);
  const ROUNDS = 4;
  let halfWidth = frame.halfWidth;
  let halfHeight = frame.halfHeight;
  for (let round = 0; round < ROUNDS; round++) {
    const distance = Math.max(halfHeight, halfWidth / aspect) * FOCAL;
    let widest = 0;
    let tallest = 0;
    points.forEach((point) => {
      const fromCenter = subtract(point, frame.center);
      const larger = distance / (distance - dot(fromCenter, axes.toCamera));
      widest = Math.max(widest, Math.abs(dot(fromCenter, axes.right)) * larger);
      tallest = Math.max(tallest, Math.abs(dot(fromCenter, axes.up)) * larger);
    });
    halfWidth = widest;
    halfHeight = tallest;
  }
  return { halfWidth: halfWidth * CARD_PICTURE_MARGIN, halfHeight: halfHeight * CARD_PICTURE_MARGIN };
}

// A WebGL canvas keeps its picture only until the browser next paints, so each one is copied out right after
// it is drawn.
function drawAccessoryPictures() {
  if (!gl || cardPicturesDrawn) return;
  cardPicturesDrawn = true;
  const { width, height, pixelRatio } = CARD_PICTURE;
  guide.acc.forEach((accessory, number) => {
    const corners = cornersOfAccessory(accessory);
    const frame = frameAround(corners, accessory.az, accessory.el);
    const size = snugSize(corners, frame, accessory.az, accessory.el, width / height);
    const framing = { center: frame.center, ...size, azimuth: accessory.az, elevation: accessory.el };
    const image = byId('accessory-cards').children[number].querySelector('img');
    drawAccessory(accessory, framing, 1, width, height, pixelRatio);
    image.src = pictureCanvas.toDataURL();
    image.hidden = false;
  });
}

// The viewer frames the ball round the accessory, so nothing leaves the picture while it turns.
function viewerFraming(accessory) {
  const frame = frameAround(cornersOfAccessory(accessory), accessory.az, accessory.el);
  return {
    center: frame.boxMiddle,
    halfWidth: frame.boxRadius,
    halfHeight: frame.boxRadius,
    azimuth: accessory.az,
    elevation: accessory.el,
  };
}

function repaintViewer() {
  if (repaintAsked) return;
  repaintAsked = true;
  requestAnimationFrame(() => {
    repaintAsked = false;
    const width = viewerStage.clientWidth;
    const height = viewerStage.clientHeight;
    if (!viewed || !width || !height) return;
    const pixelRatio = Math.min(MAX_PIXEL_RATIO, window.devicePixelRatio || 1);
    drawAccessory(viewed.accessory, viewed.framing, viewed.zoom, width, height, pixelRatio);
  });
}

function openViewer(number) {
  const accessory = guide.acc[number];
  if (!gl) {
    location.hash = `#${accessory.id}`;
    return;
  }
  viewed = { accessory, framing: viewerFraming(accessory), zoom: 1 };
  byId('viewer-name').textContent = accessory.name;
  byId('viewer-steps').href = `#${accessory.id}`;
  byId('viewer-plate').href = `#plate-${accessory.rows.join('-')}`;
  byId('viewer-plate').textContent = `${accessory.plate} in Print files`;
  viewerStage.appendChild(pictureCanvas);
  byId('viewer').showModal();
  viewerStage.focus();
  repaintViewer();
}

function closeViewer() {
  viewed = null;
  byId('stage').insertBefore(pictureCanvas, byId('stage').firstChild);
  wake();
}

function turnViewer(azimuth, elevation) {
  viewed.framing.azimuth += azimuth;
  viewed.framing.elevation = clamp(viewed.framing.elevation + elevation, -STEEPEST_DEGREES, STEEPEST_DEGREES);
  repaintViewer();
}

function zoomViewer(factor) {
  viewed.zoom = clamp(viewed.zoom * factor, VIEWER_WIDEST_ZOOM, CLOSEST_ZOOM);
  repaintViewer();
}

function resetViewer() {
  viewed.framing = viewerFraming(viewed.accessory);
  viewed.zoom = 1;
  repaintViewer();
}

function onViewerPointerMove(event) {
  const last = viewerPointers[event.pointerId];
  if (!last || !viewed) return;
  const ids = Object.keys(viewerPointers);
  if (ids.length > 1) {
    const other = viewerPointers[ids[0] === String(event.pointerId) ? ids[1] : ids[0]];
    const spreadBefore = Math.hypot(last[0] - other[0], last[1] - other[1]);
    const spreadNow = Math.hypot(event.clientX - other[0], event.clientY - other[1]);
    zoomViewer(spreadNow / Math.max(SHORTEST_PINCH_PIXELS, spreadBefore));
  } else {
    const pixelsRight = event.clientX - last[0];
    const pixelsDown = event.clientY - last[1];
    turnViewer(-pixelsRight * DEGREES_PER_PIXEL, pixelsDown * DEGREES_PER_PIXEL);
  }
  viewerPointers[event.pointerId] = [event.clientX, event.clientY];
}

function onViewerKeyDown(event) {
  const turn = VIEWER_TURN_OF_KEY[event.key];
  if (turn) {
    event.preventDefault();
    turnViewer(turn[0], turn[1]);
  } else if (event.key === '+' || event.key === '=') {
    zoomViewer(ZOOM_STEP);
  } else if (event.key === '-') {
    zoomViewer(1 / ZOOM_STEP);
  }
}

function forgetViewerPointer(event) {
  delete viewerPointers[event.pointerId];
}

function wireViewer() {
  byId('viewer').addEventListener('close', closeViewer);
  byId('viewer-close').onclick = () => byId('viewer').close();
  byId('viewer-zoom-in').onclick = () => zoomViewer(ZOOM_STEP);
  byId('viewer-zoom-out').onclick = () => zoomViewer(1 / ZOOM_STEP);
  byId('viewer-reset').onclick = resetViewer;
  viewerStage.addEventListener('pointerdown', (event) => {
    viewerPointers[event.pointerId] = [event.clientX, event.clientY];
    viewerStage.setPointerCapture(event.pointerId);
  });
  viewerStage.addEventListener('pointermove', onViewerPointerMove);
  viewerStage.addEventListener('pointerup', forgetViewerPointer);
  viewerStage.addEventListener('pointercancel', forgetViewerPointer);
  viewerStage.addEventListener('wheel', (event) => {
    event.preventDefault();
    zoomViewer(Math.exp(-event.deltaY * ZOOM_PER_WHEEL_UNIT));
  }, { passive: false });
  viewerStage.addEventListener('keydown', onViewerKeyDown);
  if ('ResizeObserver' in window) new ResizeObserver(repaintViewer).observe(viewerStage);
}

// ---- Start

function startPicture() {
  if (!gl) {
    byId('no-webgl').hidden = false;
    return;
  }
  startWebGL();
  pictureCanvas.addEventListener('webglcontextlost', (event) => event.preventDefault());
  pictureCanvas.addEventListener('webglcontextrestored', () => {
    startWebGL();
    wake();
  });
}

function start() {
  startPicture();
  wirePlaybackControls();
  wireViewControls();
  wireCarControls();
  wireCrashControls();
  wireProcedureControls();
  wirePointer();
  wireBoughtParts();
  wireColors();
  wireWiring();
  wireViewer();
  document.addEventListener('keydown', onKeyDown);
  wireArrowKeys();
  showBambuStudioLinks();
  buildMenu();
  buildProgressBar();
  buildAccessoryCards();
  window.addEventListener('hashchange', showWhatTheAddressNames);
  if ('ResizeObserver' in window) new ResizeObserver(wake).observe(byId('stage'));
  window.addEventListener('resize', wake);
  showWhatTheAddressNames();
  wake();
}

start();
