struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @location(1) out_8_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> vFace: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;
var<private> oC1_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e24 = v3_;
    let _e29 = textureSample(t0_, s0_, _e24.xy);
    r0_ = _e29;
    let _e32 = r0_;
    let _e35 = v1_;
    r0_.x = (_e32.wwww * _e35.wwww).x;
    let _e42 = r0_;
    let _e46 = c[7];
    r0_.y = (_e42.xxxx * _e46.wwww).y;
    let _e54 = c[7];
    r0_.w = _e54.wwww.w;
    let _e60 = r0_;
    let _e63 = r0_;
    let _e68 = c[4];
    r0_.x = ((_e60.xxxx * -(_e63.wwww)) + _e68.xxxx).x;
    let _e76 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e76.xxxx >= vec4(0f)));
    let _e96 = r1_;
    if ((((_e96.x < 0f) || (_e96.y < 0f)) || (_e96.z < 0f)) || (_e96.w < 0f)) {
        discard;
    }
    let _e116 = vPos;
    let _e118 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e116.xyyw);
    r0_.x = _e118.x;
    r0_.z = _e118.z;
    let _e125 = r0_;
    let _e128 = c[9];
    let _e130 = (_e125 * _e128.xyyw);
    r0_.x = _e130.x;
    r0_.z = _e130.z;
    let _e137 = r0_;
    let _e138 = _e137.xzzw;
    let _e143 = textureSample(t1_, s1_, _e138.xy);
    r1_ = _e143;
    let _e146 = r0_;
    let _e150 = c[5];
    let _e153 = r1_;
    r0_.x = ((_e146.yyyy * _e150.xxxx) + -(_e153.xxxx)).x;
    let _e162 = r0_;
    let _e166 = c[9];
    r0_.x = (_e162.xxxx + -(_e166.zzzz)).x;
    let _e174 = r0_;
    r0_ = (_e174.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e185 = r0_;
    if ((((_e185.x < 0f) || (_e185.y < 0f)) || (_e185.z < 0f)) || (_e185.w < 0f)) {
        discard;
    }
    let _e199 = vFace;
    let _e201 = v2_;
    let _e204 = v2_;
    let _e208 = select(_e204, -(_e201), (_e199 >= vec4(0f)));
    r0_.x = _e208.x;
    r0_.y = _e208.y;
    r0_.z = _e208.z;
    let _e217 = r0_;
    let _e221 = c[2];
    let _e222 = (_e217.yyyy * _e221);
    r1_.x = _e222.x;
    r1_.y = _e222.y;
    r1_.z = _e222.z;
    let _e231 = r0_;
    let _e235 = c[1];
    let _e238 = r1_;
    let _e241 = ((_e231.xxxx * _e235.xyzz) + _e238.xyzz);
    r0_.x = _e241.x;
    r0_.y = _e241.y;
    r0_.w = _e241.w;
    let _e250 = r0_;
    let _e254 = c[3];
    let _e256 = r0_;
    let _e259 = ((_e250.zzzz * _e254) + _e256.xyww);
    r0_.x = _e259.x;
    r0_.y = _e259.y;
    r0_.z = _e259.z;
    let _e268 = r0_;
    r0_.z = ((_e268.zzzz * vec4<f32>(8f, 0.0866434f, 1f, 255f).xxxx) + vec4<f32>(8f, 0.0866434f, 1f, 255f).xxxx).z;
    let _e288 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e288.zzzz.w))).z;
    let _e298 = r0_;
    let _e300 = r0_;
    let _e309 = ((_e298 * _e300.zzzz) + vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz);
    r0_.x = _e309.x;
    r0_.y = _e309.y;
    let _e317 = c[8];
    r0_.z = vec4(log2(abs(_e317.wwww.w))).z;
    let _e327 = r0_;
    oC0_.z = saturate((_e327.zzzz * vec4<f32>(8f, 0.0866434f, 1f, 255f).yyyy)).z;
    let _e347 = v0_;
    r0_.z = (vec4<f32>(-1f, -0f, 0.5f, 1f).wwww + _e347.yyyy).z;
    let _e354 = r0_;
    r0_.z = vec4(log2(abs(_e354.zzzz.w))).z;
    let _e364 = r0_;
    let _e368 = c[6];
    r0_.z = (_e364.zzzz * _e368.yyyy).z;
    let _e375 = r0_;
    let _e382 = (_e375.zzzz * vec4<f32>(8f, 0.0866434f, 1f, 255f));
    r0_.z = _e382.z;
    r0_.w = _e382.w;
    let _e389 = r0_;
    let _e390 = fract(_e389);
    r0_.z = _e390.z;
    r0_.w = _e390.w;
    let _e397 = r0_;
    let _e406 = r0_;
    let _e409 = ((_e397.wwww * -(vec4<f32>(0.003921569f, 0f, 0f, 0f))) + _e406.zwzw);
    oC1_.x = _e409.x;
    oC1_.y = _e409.y;
    let _e417 = c[10];
    oC0_.w = _e417.xxxx.w;
    let _e423 = r0_;
    oC0_.x = _e423.x;
    oC0_.y = _e423.y;
    let _e430 = r0_;
    let _e431 = _e430.xyxy;
    oC1_.z = _e431.z;
    oC1_.w = _e431.w;
    let _e438 = oC0_;
    let _e440 = oC1_;
    return Output(_e438, _e440);
}
