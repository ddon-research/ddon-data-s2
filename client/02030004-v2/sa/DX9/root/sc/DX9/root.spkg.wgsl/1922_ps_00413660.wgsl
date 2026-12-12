struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e25 = vPos;
    let _e26 = (vec4<f32>(0.5f, -0.5f, 1f, 0f).xxxx + _e25);
    r0_.x = _e26.x;
    r0_.y = _e26.y;
    let _e33 = r0_;
    let _e36 = c[6];
    let _e38 = (_e33 * _e36.zwzw);
    r0_.x = _e38.x;
    r0_.y = _e38.y;
    let _e45 = v4_;
    let _e50 = textureSample(t0_, s0_, _e45.xy);
    r1_ = _e50;
    let _e53 = r1_;
    let _e56 = r1_;
    let _e65 = ((_e53.xyxy * _e56.xyxy) + vec4<f32>(0.5f, -0.5f, 1f, 0f).yyyy);
    r0_.z = _e65.z;
    r0_.w = _e65.w;
    let _e72 = r0_;
    let _e74 = v1_;
    let _e77 = r0_;
    let _e80 = ((_e72 * _e74.wwww) + _e77.xyxy);
    r0_.z = _e80.z;
    r0_.w = _e80.w;
    let _e87 = r0_;
    let _e91 = c[8];
    let _e92 = max(_e87.zwzw, _e91);
    r2_.x = _e92.x;
    r2_.y = _e92.y;
    let _e100 = c[8];
    let _e102 = r2_;
    let _e104 = min(_e100, _e102.xyxy);
    r0_.z = _e104.z;
    r0_.w = _e104.w;
    let _e111 = r0_;
    let _e112 = _e111.zwzw;
    let _e117 = textureSample(t1_, s1_, _e112.xy);
    r2_ = _e117;
    let _e120 = r2_;
    let _e122 = r2_;
    let _e123 = (_e120 * _e122);
    r1_.x = _e123.x;
    r1_.y = _e123.y;
    r1_.z = _e123.z;
    let _e132 = r1_;
    let _e134 = v0_;
    r1_ = (_e132 * _e134);
    let _e138 = r0_;
    let _e143 = textureSample(t2_, s2_, _e138.xy);
    r0_ = _e143;
    let _e146 = r0_;
    r0_.x = vec4(dot(_e146.xyz, vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0f).xyz)).x;
    let _e160 = r0_;
    let _e164 = c[3];
    r0_.x = (_e160.xxxx + _e164.zzzz).x;
    let _e171 = r0_;
    r0_.x = vec4((1f / _e171.xxxx.w)).x;
    let _e182 = c[4];
    let _e185 = r0_;
    let _e188 = v3_;
    r0_.x = ((_e182.zzzz * _e185.xxxx) + -(_e188.zzzz)).x;
    let _e197 = r0_;
    let _e201 = v2_;
    r0_.x = (abs(_e197.xxxx) * _e201.wwww).x;
    let _e208 = r0_;
    r2_.x = min(_e208.xxxx, vec4<f32>(0.5f, -0.5f, 1f, 0f).zzzz).x;
    let _e221 = r1_;
    let _e224 = r2_;
    r0_.x = (_e221.wwww * _e224.xxxx).x;
    let _e231 = r1_;
    let _e234 = r2_;
    let _e239 = c[7];
    r0_.y = ((_e231.wwww * -(_e234.xxxx)) + _e239.xxxx).y;
    let _e247 = r0_;
    r2_ = select(-(vec4<f32>(0.5f, -0.5f, 1f, 0f).wwww), -(vec4<f32>(0.5f, -0.5f, 1f, 0f).zzzz), (_e247.yyyy >= vec4(0f)));
    let _e269 = r2_;
    if ((((_e269.x < 0f) || (_e269.y < 0f)) || (_e269.z < 0f)) || (_e269.w < 0f)) {
        discard;
    }
    let _e283 = r1_;
    let _e287 = c[5];
    let _e289 = (_e283.xxyz * _e287.wwww);
    r0_.y = _e289.y;
    r0_.z = _e289.z;
    r0_.w = _e289.w;
    let _e298 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e298.yyyy.w))).y;
    let _e308 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e308.zzzz.w))).z;
    let _e318 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e318.wwww.w))).w;
    let _e328 = r0_;
    oC0_.x = vec4((1f / _e328.yyyy.w)).x;
    let _e338 = r0_;
    oC0_.y = vec4((1f / _e338.zzzz.w)).y;
    let _e348 = r0_;
    oC0_.z = vec4((1f / _e348.wwww.w)).z;
    let _e358 = r0_;
    oC0_.w = _e358.xxxx.w;
    let _e364 = oC0_;
    return Output(_e364);
}
