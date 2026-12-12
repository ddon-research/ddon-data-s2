struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e17 = v3_;
    let _e22 = textureSample(t0_, s0_, _e17.xy);
    r0_ = _e22;
    let _e25 = v3_;
    let _e30 = textureSample(t1_, s1_, _e25.xy);
    r1_ = _e30;
    let _e33 = r1_;
    let _e37 = c[4];
    r1_ = (_e33.wwww + -(_e37.wwww));
    let _e43 = r1_;
    if ((((_e43.x < 0f) || (_e43.y < 0f)) || (_e43.z < 0f)) || (_e43.w < 0f)) {
        discard;
    }
    let _e57 = r0_;
    let _e60 = v1_;
    r0_.x = (_e57.wwww * _e60.wwww).x;
    let _e67 = r0_;
    let _e71 = c[3];
    r0_.y = (_e67.xxxx * _e71.wwww).y;
    let _e79 = c[7];
    let _e82 = v2_;
    let _e83 = (_e79.yyyy * _e82);
    r1_.x = _e83.x;
    r1_.y = _e83.y;
    r1_.z = _e83.z;
    let _e93 = c[6];
    r2_.x = _e93.x;
    r2_.y = _e93.y;
    r2_.z = _e93.z;
    let _e102 = r2_;
    let _e105 = c[7];
    let _e108 = r1_;
    let _e110 = ((_e102 * _e105.xxxx) + _e108);
    r1_.x = _e110.x;
    r1_.y = _e110.y;
    r1_.z = _e110.z;
    let _e119 = r1_;
    let _e122 = c[6];
    let _e124 = (_e119 + -(_e122));
    r1_.x = _e124.x;
    r1_.y = _e124.y;
    r1_.z = _e124.z;
    let _e133 = r1_;
    let _e136 = c[5];
    r1_ = vec4(dot(_e133.xyz, _e136.xyz));
    let _e143 = r1_;
    if ((((_e143.x < 0f) || (_e143.y < 0f)) || (_e143.z < 0f)) || (_e143.w < 0f)) {
        discard;
    }
    let _e158 = c[3];
    r0_.w = _e158.wwww.w;
    let _e164 = r0_;
    let _e167 = r0_;
    let _e172 = c[1];
    r0_.x = ((_e164.xxxx * -(_e167.wwww)) + _e172.xxxx).x;
    let _e180 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e180.xxxx >= vec4(0f)));
    let _e200 = r1_;
    if ((((_e200.x < 0f) || (_e200.y < 0f)) || (_e200.z < 0f)) || (_e200.w < 0f)) {
        discard;
    }
    let _e220 = vPos;
    let _e222 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e220.xyyw);
    r0_.x = _e222.x;
    r0_.z = _e222.z;
    let _e229 = r0_;
    let _e232 = c[8];
    let _e234 = (_e229 * _e232.xyyw);
    r0_.x = _e234.x;
    r0_.z = _e234.z;
    let _e241 = r0_;
    let _e242 = _e241.xzzw;
    let _e247 = textureSample(t2_, s2_, _e242.xy);
    r1_ = _e247;
    let _e250 = r0_;
    let _e254 = c[2];
    let _e257 = r1_;
    r0_.x = ((_e250.yyyy * _e254.xxxx) + -(_e257.xxxx)).x;
    let _e266 = r0_;
    let _e270 = c[8];
    r0_.x = (_e266.xxxx + -(_e270.zzzz)).x;
    let _e278 = r0_;
    r0_ = (_e278.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e289 = r0_;
    if ((((_e289.x < 0f) || (_e289.y < 0f)) || (_e289.z < 0f)) || (_e289.w < 0f)) {
        discard;
    }
    let _e303 = v0_;
    r0_.x = vec4((1f / _e303.yyyy.w)).x;
    let _e313 = r0_;
    let _e316 = v0_;
    r0_.x = (_e313.xxxx * _e316.xxxx).x;
    let _e323 = r0_;
    let _e330 = (_e323.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e330.x;
    r0_.y = _e330.y;
    r0_.z = _e330.z;
    let _e339 = r0_;
    let _e340 = fract(_e339);
    r0_.x = _e340.x;
    r0_.y = _e340.y;
    r0_.z = _e340.z;
    let _e349 = r0_;
    let _e359 = r0_;
    let _e361 = ((_e349.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e359);
    oC0_.x = _e361.x;
    oC0_.y = _e361.y;
    oC0_.z = _e361.z;
    let _e371 = c[1];
    oC0_.w = _e371.yyyy.w;
    let _e377 = oC0_;
    return Output(_e377);
}
