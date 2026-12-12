struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e30 = vPos;
    let _e31 = (vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx + _e30);
    r0_.x = _e31.x;
    r0_.y = _e31.y;
    let _e38 = r0_;
    let _e41 = c[6];
    let _e42 = (_e38 * _e41);
    r0_.x = _e42.x;
    r0_.y = _e42.y;
    let _e49 = r0_;
    let _e54 = textureSample(t1_, s1_, _e49.xy);
    r0_ = _e54;
    let _e57 = r0_;
    let _e62 = c[4];
    r0_.x = (-(_e57.xxxx) + _e62.xxxx).x;
    let _e69 = r0_;
    let _e73 = c[6];
    r0_.x = (_e69.xxxx + -(_e73.zzzz)).x;
    let _e81 = r0_;
    r0_ = (_e81.xxxx + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz);
    let _e92 = r0_;
    if ((((_e92.x < 0f) || (_e92.y < 0f)) || (_e92.z < 0f)) || (_e92.w < 0f)) {
        discard;
    }
    let _e106 = v3_;
    let _e111 = textureSample(t0_, s0_, _e106.xy);
    r0_ = _e111;
    let _e114 = r0_;
    let _e122 = (_e114.wyzw + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).yyyy);
    r0_.x = _e122.x;
    r0_.y = _e122.y;
    let _e129 = r0_;
    let _e131 = r0_;
    let _e132 = (_e129 + _e131);
    r0_.x = _e132.x;
    r0_.y = _e132.y;
    let _e139 = r0_;
    let _e142 = r0_;
    r0_.z = ((_e139.xxxx * -(_e142.xxxx)) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz).z;
    let _e157 = r0_;
    let _e160 = r0_;
    let _e164 = r0_;
    r0_.z = ((_e157.yyyy * -(_e160.yyyy)) + _e164.zzzz).z;
    let _e172 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e172.zzzz.w))).w;
    let _e182 = r0_;
    r0_.z = (-(_e182.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).wwww).z;
    let _e196 = r0_;
    r0_.w = vec4((1f / _e196.wwww.w)).w;
    let _e206 = r0_;
    let _e215 = r0_;
    r0_.z = select(_e215.wwww, vec4<f32>(0.01f, 8f, 0.0866434f, 0f).xxxx, (_e206.zzzz >= vec4(0f))).z;
    let _e225 = vFace;
    let _e227 = v0_;
    let _e230 = v0_;
    let _e234 = select(_e230, -(_e227), (_e225 >= vec4(0f)));
    r1_.x = _e234.x;
    r1_.y = _e234.y;
    r1_.z = _e234.z;
    let _e243 = r0_;
    let _e246 = v2_;
    let _e247 = (_e243.yyyy * _e246);
    r2_.x = _e247.x;
    r2_.y = _e247.y;
    r2_.z = _e247.z;
    let _e256 = v1_;
    let _e259 = r0_;
    let _e262 = r2_;
    let _e265 = ((_e256.xyzz * _e259.xxxx) + _e262.xyzz);
    r0_.x = _e265.x;
    r0_.y = _e265.y;
    r0_.w = _e265.w;
    let _e274 = r1_;
    let _e276 = r0_;
    let _e279 = r0_;
    let _e282 = ((_e274 * _e276.zzzz) + _e279.xyww);
    r0_.x = _e282.x;
    r0_.y = _e282.y;
    r0_.z = _e282.z;
    let _e291 = r0_;
    let _e298 = _e291.xyz;
    let _e302 = (_e291 * vec4(inverseSqrt(dot(_e298, _e298))));
    r1_.x = _e302.x;
    r1_.y = _e302.y;
    r1_.z = _e302.z;
    let _e311 = r1_;
    let _e315 = c[2];
    let _e316 = (_e311.yyyy * _e315);
    r0_.x = _e316.x;
    r0_.y = _e316.y;
    r0_.z = _e316.z;
    let _e325 = r1_;
    let _e329 = c[1];
    let _e331 = r0_;
    let _e333 = ((_e325.xxxx * _e329) + _e331);
    r0_.x = _e333.x;
    r0_.y = _e333.y;
    r0_.z = _e333.z;
    let _e342 = r1_;
    let _e346 = c[3];
    let _e348 = r0_;
    let _e350 = ((_e342.zzzz * _e346) + _e348);
    r0_.x = _e350.x;
    r0_.y = _e350.y;
    r0_.z = _e350.z;
    let _e359 = r0_;
    r0_.z = ((_e359.zzzz * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy) + vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy).z;
    let _e379 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e379.zzzz.w))).z;
    let _e389 = r0_;
    let _e391 = r0_;
    let _e400 = ((_e389 * _e391.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx);
    oC0_.x = _e400.x;
    oC0_.y = _e400.y;
    let _e408 = c[5];
    r0_.x = vec4(log2(abs(_e408.wwww.w))).x;
    let _e418 = r0_;
    oC0_.z = saturate((_e418.xxxx * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).zzzz)).z;
    let _e433 = c[7];
    oC0_.w = _e433.xxxx.w;
    let _e439 = oC0_;
    return Output(_e439);
}
