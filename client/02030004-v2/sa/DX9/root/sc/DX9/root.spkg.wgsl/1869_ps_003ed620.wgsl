struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> vFace: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e32 = vPos;
    let _e33 = (vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx + _e32);
    r0_.x = _e33.x;
    r0_.y = _e33.y;
    let _e40 = r0_;
    let _e43 = c[6];
    let _e44 = (_e40 * _e43);
    r0_.x = _e44.x;
    r0_.y = _e44.y;
    let _e51 = r0_;
    let _e56 = textureSample(t1_, s1_, _e51.xy);
    r0_ = _e56;
    let _e60 = c[4];
    let _e63 = v0_;
    let _e66 = r0_;
    r0_.x = ((_e60.xxxx * _e63.wwww) + -(_e66.xxxx)).x;
    let _e75 = r0_;
    let _e79 = c[6];
    r0_.x = (_e75.xxxx + -(_e79.zzzz)).x;
    let _e87 = r0_;
    r0_ = (_e87.xxxx + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz);
    let _e98 = r0_;
    if ((((_e98.x < 0f) || (_e98.y < 0f)) || (_e98.z < 0f)) || (_e98.w < 0f)) {
        discard;
    }
    let _e112 = v4_;
    let _e117 = textureSample(t0_, s0_, _e112.xy);
    r0_ = _e117;
    let _e120 = r0_;
    let _e128 = (_e120.wyzw + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).yyyy);
    r0_.x = _e128.x;
    r0_.y = _e128.y;
    let _e135 = r0_;
    let _e137 = r0_;
    let _e138 = (_e135 + _e137);
    r0_.x = _e138.x;
    r0_.y = _e138.y;
    let _e145 = r0_;
    let _e148 = r0_;
    r0_.z = ((_e145.xxxx * -(_e148.xxxx)) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz).z;
    let _e163 = r0_;
    let _e166 = r0_;
    let _e170 = r0_;
    r0_.z = ((_e163.yyyy * -(_e166.yyyy)) + _e170.zzzz).z;
    let _e178 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e178.zzzz.w))).w;
    let _e188 = r0_;
    r0_.z = (-(_e188.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).wwww).z;
    let _e202 = r0_;
    r0_.w = vec4((1f / _e202.wwww.w)).w;
    let _e212 = r0_;
    let _e221 = r0_;
    r0_.z = select(_e221.wwww, vec4<f32>(0.01f, 8f, 0.0866434f, 0f).xxxx, (_e212.zzzz >= vec4(0f))).z;
    let _e231 = vFace;
    let _e233 = v1_;
    let _e236 = v1_;
    let _e240 = select(_e236, -(_e233), (_e231 >= vec4(0f)));
    r1_.x = _e240.x;
    r1_.y = _e240.y;
    r1_.z = _e240.z;
    let _e249 = r0_;
    let _e252 = v3_;
    let _e253 = (_e249.yyyy * _e252);
    r2_.x = _e253.x;
    r2_.y = _e253.y;
    r2_.z = _e253.z;
    let _e262 = v2_;
    let _e265 = r0_;
    let _e268 = r2_;
    let _e271 = ((_e262.xyzz * _e265.xxxx) + _e268.xyzz);
    r0_.x = _e271.x;
    r0_.y = _e271.y;
    r0_.w = _e271.w;
    let _e280 = r1_;
    let _e282 = r0_;
    let _e285 = r0_;
    let _e288 = ((_e280 * _e282.zzzz) + _e285.xyww);
    r0_.x = _e288.x;
    r0_.y = _e288.y;
    r0_.z = _e288.z;
    let _e297 = r0_;
    let _e304 = _e297.xyz;
    let _e308 = (_e297 * vec4(inverseSqrt(dot(_e304, _e304))));
    r1_.x = _e308.x;
    r1_.y = _e308.y;
    r1_.z = _e308.z;
    let _e317 = r1_;
    let _e321 = c[2];
    let _e322 = (_e317.yyyy * _e321);
    r0_.x = _e322.x;
    r0_.y = _e322.y;
    r0_.z = _e322.z;
    let _e331 = r1_;
    let _e335 = c[1];
    let _e337 = r0_;
    let _e339 = ((_e331.xxxx * _e335) + _e337);
    r0_.x = _e339.x;
    r0_.y = _e339.y;
    r0_.z = _e339.z;
    let _e348 = r1_;
    let _e352 = c[3];
    let _e354 = r0_;
    let _e356 = ((_e348.zzzz * _e352) + _e354);
    r0_.x = _e356.x;
    r0_.y = _e356.y;
    r0_.z = _e356.z;
    let _e365 = r0_;
    r0_.z = ((_e365.zzzz * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy) + vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy).z;
    let _e385 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e385.zzzz.w))).z;
    let _e395 = r0_;
    let _e397 = r0_;
    let _e406 = ((_e395 * _e397.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx);
    oC0_.x = _e406.x;
    oC0_.y = _e406.y;
    let _e414 = c[5];
    r0_.x = vec4(log2(abs(_e414.wwww.w))).x;
    let _e424 = r0_;
    oC0_.z = saturate((_e424.xxxx * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).zzzz)).z;
    let _e439 = c[7];
    oC0_.w = _e439.xxxx.w;
    let _e445 = oC0_;
    return Output(_e445);
}
