struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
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
var<private> r4_: vec4<f32>;
var<private> r5_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e7 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r0_.z = _e7.z;
    r0_.w = _e7.w;
    let _e20 = v0_;
    r1_.x = (vec4<f32>(32768f, 1f, 0f, 2f).xxxx * _e20.wwww).x;
    let _e27 = r1_;
    r1_.y = fract(_e27.xxxx).y;
    let _e34 = r1_;
    let _e38 = r1_;
    r1_.x = (-(_e34.yyyy) + _e38.xxxx).x;
    let _e45 = r1_;
    let _e49 = c[7];
    let _e53 = c[7];
    r1_.x = ((_e45.xxxx * _e49.xxxx) + _e53.yyyy).x;
    let _e64 = vec4<f32>(32768f, 1f, 0f, 2f);
    r2_.y = _e64.y;
    r2_.z = _e64.z;
    r2_.w = _e64.w;
    let _e73 = r2_;
    let _e77 = c[7];
    let _e79 = (_e73.xyzz * _e77.zzzz);
    r1_.y = _e79.y;
    r1_.z = _e79.z;
    r1_.w = _e79.w;
    let _e89 = c[8];
    let _e91 = r2_;
    let _e94 = r1_;
    let _e96 = ((_e89 * _e91.yzzw) + _e94);
    r0_.x = _e96.x;
    r0_.y = _e96.y;
    let _e103 = r0_;
    let _e108 = textureSampleLevel(t0_, s0_, _e103.xy, _e103.w);
    r0_ = _e108;
    let _e111 = v0_;
    r3_ = ((_e111.xyzx * vec4<f32>(32768f, 1f, 0f, 2f).yyyz) + vec4<f32>(32768f, 1f, 0f, 2f).zzzy);
    let _e129 = r0_;
    let _e131 = r3_;
    r0_.y = vec4(dot(_e129, _e131)).y;
    let _e138 = r0_;
    let _e142 = c[2];
    r4_ = (_e138.yyyy * _e142);
    let _e146 = r1_;
    let _e151 = textureSampleLevel(t0_, s0_, _e146.xy, _e146.w);
    r5_ = _e151;
    let _e155 = c[8];
    let _e157 = r2_;
    let _e160 = r1_;
    let _e162 = ((_e155 * _e157.wzzw) + _e160);
    r1_.x = _e162.x;
    r1_.y = _e162.y;
    let _e169 = r5_;
    let _e171 = r3_;
    r0_.x = vec4(dot(_e169, _e171)).x;
    let _e178 = r0_;
    let _e182 = c[1];
    let _e184 = r4_;
    r2_ = ((_e178.xxxx * _e182) + _e184);
    let _e193 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r1_.z = _e193.z;
    r1_.w = _e193.w;
    let _e200 = r1_;
    let _e205 = textureSampleLevel(t0_, s0_, _e200.xy, _e200.w);
    r1_ = _e205;
    let _e208 = r1_;
    let _e210 = r3_;
    r0_.z = vec4(dot(_e208, _e210)).z;
    let _e217 = r0_;
    let _e221 = c[3];
    let _e223 = r2_;
    r1_ = ((_e217.zzzz * _e221) + _e223);
    let _e228 = r0_;
    o2_.x = _e228.x;
    o2_.y = _e228.y;
    o2_.z = _e228.z;
    let _e237 = r1_;
    let _e240 = c[4];
    r0_ = (_e237 + _e240);
    let _e245 = c[6];
    let _e248 = r0_;
    let _e252 = r0_;
    o0_.x = ((_e245.xxxx * -(_e248.wwww)) + _e252.xxxx).x;
    let _e261 = c[6];
    let _e264 = r0_;
    let _e267 = r0_;
    o0_.y = ((_e261.yyyy * _e264.wwww) + _e267.yyyy).y;
    let _e275 = r0_;
    let _e279 = c[5];
    o0_.z = (_e275.zzzz + _e279.zzzz).z;
    let _e286 = r0_;
    o0_.w = _e286.wwww.w;
    let _e292 = r0_;
    let _e293 = _e292.zwzw;
    o1_.x = _e293.x;
    o1_.y = _e293.y;
    o2_.w = vec4<f32>(32768f, 1f, 0f, 2f).zzzz.w;
    let _e309 = o0_;
    let _e311 = o1_;
    let _e313 = o2_;
    return Output(_e309, _e311, _e313);
}
