struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e21 = vPos;
    let _e22 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e21);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    let _e29 = v2_;
    let _e34 = textureSample(t0_, s0_, _e29.xy);
    r1_ = _e34;
    let _e37 = r1_;
    let _e40 = v1_;
    r0_.z = (_e37.wwww * _e40.wwww).z;
    let _e47 = r0_;
    let _e50 = c[7];
    let _e52 = (_e47 * _e50.zwzw);
    r1_.x = _e52.x;
    r1_.y = _e52.y;
    let _e59 = r1_;
    let _e64 = textureSample(t1_, s1_, _e59.xy);
    r1_ = _e64;
    let _e67 = r1_;
    r0_.w = vec4(dot(_e67.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).w;
    let _e82 = r0_;
    let _e86 = c[3];
    r0_.w = (_e82.wwww + _e86.zzzz).w;
    let _e93 = r0_;
    r0_.w = vec4((1f / _e93.wwww.w)).w;
    let _e104 = c[4];
    let _e107 = r0_;
    let _e110 = v0_;
    r0_.w = ((_e104.zzzz * _e107.wwww) + -(_e110.yyyy)).w;
    let _e120 = c[9];
    r1_.x = vec4((1f / _e120.wwww.w)).x;
    let _e130 = r0_;
    let _e134 = r1_;
    r0_.w = (abs(_e130.wwww) * _e134.xxxx).w;
    let _e141 = r0_;
    r1_.x = min(_e141.wwww, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e154 = r0_;
    let _e157 = r1_;
    r0_.z = (_e154.zzzz * _e157.xxxx).z;
    let _e164 = r0_;
    let _e168 = c[8];
    r0_.w = (_e164.zzzz * _e168.wwww).w;
    let _e176 = c[8];
    r1_.w = _e176.wwww.w;
    let _e182 = r0_;
    let _e185 = r1_;
    let _e190 = c[5];
    r0_.z = ((_e182.zzzz * -(_e185.wwww)) + _e190.xxxx).z;
    let _e198 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, -255f, -65025f).yyyy, vec4<f32>(-1f, -0f, -255f, -65025f).xxxx, (_e198.zzzz >= vec4(0f)));
    let _e218 = r1_;
    if ((((_e218.x < 0f) || (_e218.y < 0f)) || (_e218.z < 0f)) || (_e218.w < 0f)) {
        discard;
    }
    let _e232 = r0_;
    let _e235 = c[10];
    let _e236 = (_e232 * _e235);
    r0_.x = _e236.x;
    r0_.y = _e236.y;
    let _e243 = r0_;
    let _e248 = textureSample(t2_, s2_, _e243.xy);
    r1_ = _e248;
    let _e251 = r0_;
    let _e255 = c[6];
    let _e258 = r1_;
    r0_.x = ((_e251.wwww * _e255.xxxx) + -(_e258.xxxx)).x;
    let _e267 = r0_;
    let _e271 = c[10];
    r0_.x = (_e267.xxxx + -(_e271.zzzz)).x;
    let _e279 = r0_;
    r0_ = (_e279.xxxx + vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    let _e290 = r0_;
    if ((((_e290.x < 0f) || (_e290.y < 0f)) || (_e290.z < 0f)) || (_e290.w < 0f)) {
        discard;
    }
    let _e304 = v0_;
    r0_.x = vec4((1f / _e304.yyyy.w)).x;
    let _e314 = r0_;
    let _e317 = v0_;
    r0_.x = (_e314.xxxx * _e317.xxxx).x;
    let _e324 = r0_;
    let _e333 = (_e324.xxxx * -(vec4<f32>(-1f, -0f, -255f, -65025f).xzww));
    r0_.x = _e333.x;
    r0_.y = _e333.y;
    r0_.z = _e333.z;
    let _e342 = r0_;
    let _e343 = fract(_e342);
    r0_.x = _e343.x;
    r0_.y = _e343.y;
    r0_.z = _e343.z;
    let _e352 = r0_;
    let _e362 = r0_;
    let _e364 = ((_e352.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e362);
    oC0_.x = _e364.x;
    oC0_.y = _e364.y;
    oC0_.z = _e364.z;
    let _e374 = c[5];
    oC0_.w = _e374.yyyy.w;
    let _e380 = oC0_;
    return Output(_e380);
}
