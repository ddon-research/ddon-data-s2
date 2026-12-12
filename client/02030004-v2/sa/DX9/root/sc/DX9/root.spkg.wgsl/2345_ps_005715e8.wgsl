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
    let _e26 = (vec4<f32>(0.5f, 2f, -1.5f, 1f).xxxx + _e25);
    r0_.x = _e26.x;
    r0_.y = _e26.y;
    let _e33 = r0_;
    let _e36 = c[5];
    let _e38 = (_e33 * _e36.zwzw);
    r0_.x = _e38.x;
    r0_.y = _e38.y;
    let _e45 = v4_;
    let _e50 = textureSample(t0_, s0_, _e45.xy);
    r1_ = _e50;
    let _e53 = r1_;
    let _e68 = ((_e53.xyxy * vec4<f32>(0.5f, 2f, -1.5f, 1f).yyyy) + vec4<f32>(0.5f, 2f, -1.5f, 1f).zzzz);
    r0_.z = _e68.z;
    r0_.w = _e68.w;
    let _e75 = r0_;
    let _e77 = v1_;
    let _e80 = r0_;
    let _e83 = ((_e75 * _e77.wwww) + _e80.xyxy);
    r0_.z = _e83.z;
    r0_.w = _e83.w;
    let _e90 = r0_;
    let _e94 = c[7];
    let _e95 = max(_e90.zwzw, _e94);
    r2_.x = _e95.x;
    r2_.y = _e95.y;
    let _e103 = c[7];
    let _e105 = r2_;
    let _e107 = min(_e103, _e105.xyxy);
    r0_.z = _e107.z;
    r0_.w = _e107.w;
    let _e114 = r0_;
    let _e115 = _e114.zwzw;
    let _e120 = textureSample(t1_, s1_, _e115.xy);
    r2_ = _e120;
    let _e123 = r2_;
    let _e125 = r2_;
    let _e126 = (_e123 * _e125);
    r1_.x = _e126.x;
    r1_.y = _e126.y;
    r1_.z = _e126.z;
    let _e135 = r1_;
    let _e137 = v0_;
    r1_ = (_e135 * _e137);
    let _e141 = r0_;
    let _e146 = textureSample(t2_, s2_, _e141.xy);
    r0_ = _e146;
    let _e149 = r0_;
    r0_.x = vec4(dot(_e149.xyz, vec4<f32>(1f, 0.003921569f, 0.0000153787f, -5.77078f).xyz)).x;
    let _e163 = r0_;
    let _e167 = c[3];
    r0_.x = (_e163.xxxx + _e167.zzzz).x;
    let _e174 = r0_;
    r0_.x = vec4((1f / _e174.xxxx.w)).x;
    let _e185 = c[4];
    let _e188 = r0_;
    let _e191 = v3_;
    r0_.x = ((_e185.zzzz * _e188.xxxx) + -(_e191.zzzz)).x;
    let _e200 = r0_;
    let _e204 = v2_;
    r0_.x = (abs(_e200.xxxx) * _e204.wwww).x;
    let _e211 = r0_;
    r2_.x = min(_e211.xxxx, vec4<f32>(0.5f, 2f, -1.5f, 1f).wwww).x;
    let _e224 = r1_;
    let _e227 = r2_;
    let _e231 = c[8];
    r0_.x = ((_e224.wwww * _e227.xxxx) + -(_e231.xxxx)).x;
    let _e241 = c[8];
    let _e246 = c[8];
    r0_.y = (-(_e241.xxxx) + _e246.yyyy).y;
    let _e253 = r0_;
    r0_.y = vec4((1f / _e253.yyyy.w)).y;
    let _e263 = r0_;
    let _e266 = r0_;
    r0_.x = saturate((_e263.yyyy * _e266.xxxx)).x;
    let _e274 = r0_;
    let _e278 = c[8];
    r0_.x = (_e274.xxxx * _e278.zzzz).x;
    let _e285 = r0_;
    r0_.x = (_e285.xxxx * vec4<f32>(1f, 0.003921569f, 0.0000153787f, -5.77078f).wwww).x;
    let _e298 = r0_;
    r0_.x = vec4(exp2(_e298.xxxx.w)).x;
    let _e307 = r0_;
    r0_.x = (-(_e307.xxxx) + vec4<f32>(0.5f, 2f, -1.5f, 1f).wwww).x;
    let _e321 = r0_;
    let _e326 = c[6];
    r0_.y = (-(_e321.xxxx) + _e326.xxxx).y;
    let _e333 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e333.yyyy >= vec4(0f)));
    let _e353 = r2_;
    if ((((_e353.x < 0f) || (_e353.y < 0f)) || (_e353.z < 0f)) || (_e353.w < 0f)) {
        discard;
    }
    let _e367 = r1_;
    r0_.y = vec4(inverseSqrt(abs(_e367.xxxx.w))).y;
    let _e377 = r1_;
    r0_.z = vec4(inverseSqrt(abs(_e377.yyyy.w))).z;
    let _e387 = r1_;
    r0_.w = vec4(inverseSqrt(abs(_e387.zzzz.w))).w;
    let _e397 = r0_;
    oC0_.x = vec4((1f / _e397.yyyy.w)).x;
    let _e407 = r0_;
    oC0_.y = vec4((1f / _e407.zzzz.w)).y;
    let _e417 = r0_;
    oC0_.z = vec4((1f / _e417.wwww.w)).z;
    let _e427 = r0_;
    oC0_.w = _e427.xxxx.w;
    let _e433 = oC0_;
    return Output(_e433);
}
