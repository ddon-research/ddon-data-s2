struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r3_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o4_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e9 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r0_.z = _e9.z;
    r0_.w = _e9.w;
    let _e22 = v0_;
    r1_.x = (vec4<f32>(32768f, 1f, 0f, 2f).xxxx * _e22.wwww).x;
    let _e29 = r1_;
    r1_.y = fract(_e29.xxxx).y;
    let _e36 = r1_;
    let _e40 = r1_;
    r1_.x = (-(_e36.yyyy) + _e40.xxxx).x;
    let _e47 = r1_;
    let _e51 = c[6];
    let _e55 = c[6];
    r1_.x = ((_e47.xxxx * _e51.xxxx) + _e55.yyyy).x;
    let _e66 = vec4<f32>(32768f, 1f, 0f, 2f);
    r2_.y = _e66.y;
    r2_.z = _e66.z;
    r2_.w = _e66.w;
    let _e75 = r2_;
    let _e79 = c[6];
    let _e81 = (_e75.xyzz * _e79.zzzz);
    r1_.y = _e81.y;
    r1_.z = _e81.z;
    r1_.w = _e81.w;
    let _e91 = c[7];
    let _e93 = r2_;
    let _e96 = r1_;
    let _e98 = ((_e91 * _e93.yzzw) + _e96);
    r0_.x = _e98.x;
    r0_.y = _e98.y;
    let _e105 = r0_;
    let _e110 = textureSampleLevel(t0_, s0_, _e105.xy, _e105.w);
    r0_ = _e110;
    let _e113 = v0_;
    r3_ = ((_e113.xyzx * vec4<f32>(32768f, 1f, 0f, 2f).yyyz) + vec4<f32>(32768f, 1f, 0f, 2f).zzzy);
    let _e131 = r0_;
    let _e133 = r3_;
    r0_.y = vec4(dot(_e131, _e133)).y;
    let _e141 = c[7];
    let _e143 = r2_;
    let _e146 = r1_;
    let _e148 = ((_e141 * _e143.wzzw) + _e146);
    r2_.x = _e148.x;
    r2_.y = _e148.y;
    let _e155 = r1_;
    let _e160 = textureSampleLevel(t0_, s0_, _e155.xy, _e155.w);
    r1_ = _e160;
    let _e163 = r1_;
    let _e165 = r3_;
    r0_.x = vec4(dot(_e163, _e165)).x;
    let _e176 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r2_.z = _e176.z;
    r2_.w = _e176.w;
    let _e183 = r2_;
    let _e188 = textureSampleLevel(t0_, s0_, _e183.xy, _e183.w);
    r1_ = _e188;
    let _e191 = r1_;
    let _e193 = r3_;
    r0_.z = vec4(dot(_e191, _e193)).z;
    let _e201 = c[8];
    r1_.y = _e201.y;
    r1_.z = _e201.z;
    r1_.w = _e201.w;
    let _e210 = r1_;
    let _e214 = c[9];
    let _e217 = r0_;
    let _e219 = ((_e210.yzww * _e214.xxxx) + _e217);
    r0_.x = _e219.x;
    r0_.y = _e219.y;
    r0_.z = _e219.z;
    let _e228 = r0_;
    let _e232 = c[2];
    r1_ = (_e228.yyyy * _e232);
    let _e236 = r0_;
    let _e240 = c[1];
    let _e242 = r1_;
    r1_ = ((_e236.xxxx * _e240) + _e242);
    let _e247 = r0_;
    let _e251 = c[3];
    let _e253 = r1_;
    r1_ = ((_e247.zzzz * _e251) + _e253);
    let _e258 = r0_;
    o3_.x = _e258.x;
    o3_.y = _e258.y;
    o3_.z = _e258.z;
    let _e267 = r1_;
    let _e270 = c[4];
    r0_ = (_e267 + _e270);
    let _e275 = c[5];
    let _e278 = r0_;
    let _e282 = r0_;
    o0_.x = ((_e275.xxxx * -(_e278.wwww)) + _e282.xxxx).x;
    let _e291 = c[5];
    let _e294 = r0_;
    let _e297 = r0_;
    o0_.y = ((_e291.yyyy * _e294.wwww) + _e297.yyyy).y;
    let _e305 = r0_;
    o0_.z = _e305.z;
    o0_.w = _e305.w;
    let _e312 = r0_;
    let _e313 = _e312.zwzw;
    o1_.x = _e313.x;
    o1_.y = _e313.y;
    o2_ = vec4<f32>(32768f, 1f, 0f, 2f).zzzy;
    o3_.w = vec4<f32>(32768f, 1f, 0f, 2f).zzzz.w;
    let _e336 = v1_;
    o4_ = _e336.xyxy;
    let _e340 = o0_;
    let _e342 = o1_;
    let _e344 = o2_;
    let _e346 = o3_;
    let _e348 = o4_;
    return Output(_e340, _e342, _e344, _e346, _e348);
}
