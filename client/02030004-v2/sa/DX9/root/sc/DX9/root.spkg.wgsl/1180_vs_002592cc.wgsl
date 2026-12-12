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
    let _e49 = c[6];
    let _e53 = c[6];
    r1_.x = ((_e45.xxxx * _e49.xxxx) + _e53.yyyy).x;
    let _e64 = vec4<f32>(32768f, 1f, 0f, 2f);
    r2_.y = _e64.y;
    r2_.z = _e64.z;
    r2_.w = _e64.w;
    let _e73 = r2_;
    let _e77 = c[6];
    let _e79 = (_e73.xyzz * _e77.zzzz);
    r1_.y = _e79.y;
    r1_.z = _e79.z;
    r1_.w = _e79.w;
    let _e89 = c[7];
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
    let _e139 = c[7];
    let _e141 = r2_;
    let _e144 = r1_;
    let _e146 = ((_e139 * _e141.wzzw) + _e144);
    r2_.x = _e146.x;
    r2_.y = _e146.y;
    let _e153 = r1_;
    let _e158 = textureSampleLevel(t0_, s0_, _e153.xy, _e153.w);
    r1_ = _e158;
    let _e161 = r1_;
    let _e163 = r3_;
    r0_.x = vec4(dot(_e161, _e163)).x;
    let _e174 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r2_.z = _e174.z;
    r2_.w = _e174.w;
    let _e181 = r2_;
    let _e186 = textureSampleLevel(t0_, s0_, _e181.xy, _e181.w);
    r1_ = _e186;
    let _e189 = r1_;
    let _e191 = r3_;
    r0_.z = vec4(dot(_e189, _e191)).z;
    let _e199 = c[8];
    r1_.y = _e199.y;
    r1_.z = _e199.z;
    r1_.w = _e199.w;
    let _e208 = r1_;
    let _e212 = c[9];
    let _e215 = r0_;
    let _e217 = ((_e208.yzww * _e212.xxxx) + _e215);
    r0_.x = _e217.x;
    r0_.y = _e217.y;
    r0_.z = _e217.z;
    let _e226 = r0_;
    let _e230 = c[2];
    r1_ = (_e226.yyyy * _e230);
    let _e234 = r0_;
    let _e238 = c[1];
    let _e240 = r1_;
    r1_ = ((_e234.xxxx * _e238) + _e240);
    let _e245 = r0_;
    let _e249 = c[3];
    let _e251 = r1_;
    r1_ = ((_e245.zzzz * _e249) + _e251);
    let _e256 = r0_;
    o2_.x = _e256.x;
    o2_.y = _e256.y;
    o2_.z = _e256.z;
    let _e265 = r1_;
    let _e268 = c[4];
    r0_ = (_e265 + _e268);
    let _e273 = c[5];
    let _e276 = r0_;
    let _e280 = r0_;
    o0_.x = ((_e273.xxxx * -(_e276.wwww)) + _e280.xxxx).x;
    let _e289 = c[5];
    let _e292 = r0_;
    let _e295 = r0_;
    o0_.y = ((_e289.yyyy * _e292.wwww) + _e295.yyyy).y;
    let _e303 = r0_;
    o0_.z = _e303.z;
    o0_.w = _e303.w;
    let _e310 = r0_;
    let _e311 = _e310.zwzw;
    o1_.x = _e311.x;
    o1_.y = _e311.y;
    o2_.w = vec4<f32>(32768f, 1f, 0f, 2f).zzzz.w;
    let _e327 = o0_;
    let _e329 = o1_;
    let _e331 = o2_;
    return Output(_e327, _e329, _e331);
}
