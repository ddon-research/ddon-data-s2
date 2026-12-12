struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @location(7) in_v5_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e27 = vPos;
    let _e28 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e27);
    r0_.x = _e28.x;
    r0_.y = _e28.y;
    let _e35 = r0_;
    let _e38 = c[6];
    let _e40 = (_e35 * _e38.zwzw);
    r0_.x = _e40.x;
    r0_.y = _e40.y;
    let _e47 = v5_;
    let _e52 = textureSample(t0_, s0_, _e47.xy);
    r1_ = _e52;
    let _e55 = r1_;
    let _e57 = r1_;
    let _e58 = (_e55 * _e57);
    r1_.x = _e58.x;
    r1_.y = _e58.y;
    r1_.z = _e58.z;
    let _e67 = r1_;
    let _e69 = v0_;
    r1_ = (_e67 * _e69);
    let _e73 = r0_;
    let _e78 = textureSample(t1_, s1_, _e73.xy);
    r0_ = _e78;
    let _e81 = r0_;
    r0_.x = vec4(dot(_e81.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e96 = r0_;
    let _e100 = c[3];
    r0_.x = (_e96.xxxx + _e100.zzzz).x;
    let _e107 = r0_;
    r0_.x = vec4((1f / _e107.xxxx.w)).x;
    let _e118 = c[4];
    let _e121 = r0_;
    let _e124 = v4_;
    r0_.x = ((_e118.zzzz * _e121.xxxx) + -(_e124.zzzz)).x;
    let _e133 = r0_;
    let _e137 = v3_;
    let _e147 = ((abs(_e133.xxxx) * _e137.wwww) + -(vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yxzw));
    r0_.x = _e147.x;
    r0_.y = _e147.y;
    let _e154 = r0_;
    let _e163 = r0_;
    r0_.x = select(abs(_e163.yyyy), vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx, (_e154.xxxx >= vec4(0f))).x;
    let _e174 = r0_;
    r0_.x = ((_e174.xxxx * -(vec4<f32>(2f, 1f, -1f, -0f).xxxx)) + vec4<f32>(2f, 1f, -1f, -0f).yyyy).x;
    let _e195 = r0_;
    let _e198 = r1_;
    r0_.y = (_e195.xxxx * _e198.wwww).y;
    let _e205 = r1_;
    let _e208 = r0_;
    let _e213 = c[7];
    r0_.x = ((_e205.wwww * -(_e208.xxxx)) + _e213.xxxx).x;
    let _e221 = r0_;
    r2_ = select(vec4<f32>(2f, 1f, -1f, -0f).wwww, vec4<f32>(2f, 1f, -1f, -0f).zzzz, (_e221.xxxx >= vec4(0f)));
    let _e241 = r2_;
    if ((((_e241.x < 0f) || (_e241.y < 0f)) || (_e241.z < 0f)) || (_e241.w < 0f)) {
        discard;
    }
    let _e255 = v2_;
    let _e263 = min(_e255.xyyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    r0_.x = _e263.x;
    r0_.z = _e263.z;
    r0_.w = _e263.w;
    let _e272 = r1_;
    let _e275 = r0_;
    let _e277 = v1_;
    let _e280 = ((_e272.xyyz * _e275) + _e277.xyyz);
    r0_.x = _e280.x;
    r0_.z = _e280.z;
    r0_.w = _e280.w;
    let _e289 = r0_;
    let _e292 = c[5];
    let _e294 = (_e289 * _e292.xxxx);
    r0_.x = _e294.x;
    r0_.z = _e294.z;
    r0_.w = _e294.w;
    let _e303 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e303.xxxx.w))).x;
    let _e313 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e313.zzzz.w))).z;
    let _e323 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e323.wwww.w))).w;
    let _e333 = r0_;
    oC0_.x = vec4((1f / _e333.xxxx.w)).x;
    let _e343 = r0_;
    oC0_.y = vec4((1f / _e343.zzzz.w)).y;
    let _e353 = r0_;
    oC0_.z = vec4((1f / _e353.wwww.w)).z;
    let _e363 = r0_;
    oC0_.w = _e363.yyyy.w;
    let _e369 = oC0_;
    return Output(_e369);
}
