struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e23 = vPos;
    let _e24 = (vec4<f32>(0.5f, -0.5f, 0f, 1f).xxxx + _e23);
    r0_.x = _e24.x;
    r0_.y = _e24.y;
    let _e31 = v3_;
    let _e36 = textureSample(t0_, s0_, _e31.xy);
    r1_ = _e36;
    let _e39 = r1_;
    let _e42 = r1_;
    let _e51 = ((_e39.xyxy * _e42.xyxy) + vec4<f32>(0.5f, -0.5f, 0f, 1f).yyyy);
    r0_.z = _e51.z;
    r0_.w = _e51.w;
    let _e59 = c[2];
    let _e62 = v2_;
    let _e64 = (_e59.zwzw * _e62.yyyy);
    r2_.x = _e64.x;
    r2_.y = _e64.y;
    let _e71 = v2_;
    let _e75 = c[1];
    let _e78 = r2_;
    let _e80 = ((_e71.xxxx * _e75.zwzw) + _e78);
    r2_.x = _e80.x;
    r2_.y = _e80.y;
    let _e87 = v2_;
    let _e91 = c[3];
    let _e94 = r2_;
    let _e96 = ((_e87.zzzz * _e91.zwzw) + _e94);
    r2_.x = _e96.x;
    r2_.y = _e96.y;
    let _e103 = r2_;
    let _e106 = c[4];
    let _e108 = (_e103 + _e106.zwzw);
    r2_.x = _e108.x;
    r2_.y = _e108.y;
    let _e115 = r0_;
    let _e117 = v1_;
    let _e119 = (_e115 * _e117.wwww);
    r0_.z = _e119.z;
    r0_.w = _e119.w;
    let _e126 = r0_;
    let _e130 = c[5];
    let _e132 = r0_;
    let _e134 = ((_e126.xyxy * _e130) + _e132);
    r2_.z = _e134.z;
    r2_.w = _e134.w;
    let _e141 = r2_;
    let _e145 = c[8];
    let _e146 = max(_e141.zwzw, _e145);
    r3_.x = _e146.x;
    r3_.y = _e146.y;
    let _e154 = c[8];
    let _e157 = r3_;
    let _e158 = min(_e154.zwzw, _e157);
    r4_.x = _e158.x;
    r4_.y = _e158.y;
    let _e169 = vec4<f32>(0.5f, -0.5f, 0f, 1f).xyxz;
    r4_.z = _e169.z;
    r4_.w = _e169.w;
    let _e176 = r4_;
    let _e181 = textureSampleLevel(t1_, s1_, _e176.xy, _e176.w);
    r3_ = _e181;
    let _e184 = r3_;
    r2_.z = vec4(dot(_e184.xyz, vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0f).xyz)).z;
    let _e198 = r2_;
    r2_.y = vec4((1f / _e198.yyyy.w)).y;
    let _e208 = r2_;
    let _e211 = r2_;
    let _e215 = r2_;
    r2_.x = ((_e208.xxxx * -(_e211.yyyy)) + _e215.zzzz).x;
    let _e223 = r2_;
    let _e227 = c[7];
    r2_.x = (_e223.xxxx + -(_e227.wwww)).x;
    let _e235 = r2_;
    let _e238 = r0_;
    let _e248 = select(vec4<f32>(0.5f, -0.5f, 0f, 1f).zzzz, _e238, (_e235.xxxx >= vec4(0f)));
    r0_.z = _e248.z;
    r0_.w = _e248.w;
    let _e255 = r0_;
    let _e258 = c[5];
    let _e261 = r0_;
    let _e264 = ((_e255 * _e258.zwzw) + _e261.zwzw);
    r0_.x = _e264.x;
    r0_.y = _e264.y;
    let _e271 = r0_;
    let _e274 = c[8];
    let _e275 = max(_e271, _e274);
    r2_.x = _e275.x;
    r2_.y = _e275.y;
    let _e283 = c[8];
    let _e286 = r2_;
    let _e287 = min(_e283.zwzw, _e286);
    r0_.x = _e287.x;
    r0_.y = _e287.y;
    let _e294 = r0_;
    let _e299 = textureSample(t2_, s2_, _e294.xy);
    r0_ = _e299;
    let _e302 = r0_;
    let _e304 = r0_;
    let _e305 = (_e302 * _e304);
    r1_.x = _e305.x;
    r1_.y = _e305.y;
    r1_.z = _e305.z;
    let _e314 = r1_;
    let _e316 = v0_;
    r0_ = (_e314 * _e316);
    let _e320 = v0_;
    let _e323 = r1_;
    let _e328 = c[6];
    r1_.x = ((_e320.wwww * -(_e323.wwww)) + _e328.xxxx).x;
    let _e336 = r1_;
    r1_ = select(-(vec4<f32>(0.5f, -0.5f, 0f, 1f).zzzz), -(vec4<f32>(0.5f, -0.5f, 0f, 1f).wwww), (_e336.xxxx >= vec4(0f)));
    let _e358 = r1_;
    if ((((_e358.x < 0f) || (_e358.y < 0f)) || (_e358.z < 0f)) || (_e358.w < 0f)) {
        discard;
    }
    let _e372 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e372.xxxx.w))).x;
    let _e382 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e382.yyyy.w))).y;
    let _e392 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e392.zzzz.w))).z;
    let _e402 = r0_;
    oC0_.x = vec4((1f / _e402.xxxx.w)).x;
    let _e412 = r0_;
    oC0_.y = vec4((1f / _e412.yyyy.w)).y;
    let _e422 = r0_;
    oC0_.z = vec4((1f / _e422.zzzz.w)).z;
    let _e432 = r0_;
    oC0_.w = _e432.wwww.w;
    let _e438 = oC0_;
    return Output(_e438);
}
