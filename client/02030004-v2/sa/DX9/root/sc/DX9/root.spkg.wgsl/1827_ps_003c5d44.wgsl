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
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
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
    let _e31 = (vec4<f32>(0.5f, -0.49803922f, 2f, 1f).xxxx + _e30);
    r0_.x = _e31.x;
    r0_.y = _e31.y;
    let _e38 = r0_;
    let _e41 = c[7];
    let _e42 = (_e38 * _e41);
    r0_.x = _e42.x;
    r0_.y = _e42.y;
    let _e49 = r0_;
    let _e54 = textureSample(t2_, s2_, _e49.xy);
    r0_ = _e54;
    let _e57 = r0_;
    let _e62 = c[4];
    r0_.x = (-(_e57.xxxx) + _e62.xxxx).x;
    let _e69 = r0_;
    let _e73 = c[7];
    r0_.x = (_e69.xxxx + -(_e73.zzzz)).x;
    let _e81 = r0_;
    r0_ = (_e81.xxxx + vec4<f32>(0.5f, -0.49803922f, 2f, 1f).wwww);
    let _e92 = r0_;
    if ((((_e92.x < 0f) || (_e92.y < 0f)) || (_e92.z < 0f)) || (_e92.w < 0f)) {
        discard;
    }
    let _e107 = c[5];
    let _e110 = v3_;
    let _e112 = (_e107.yyyy * _e110.zwzw);
    r0_.x = _e112.x;
    r0_.y = _e112.y;
    let _e119 = r0_;
    let _e124 = textureSample(t1_, s1_, _e119.xy);
    r0_ = _e124;
    let _e127 = r0_;
    let _e135 = (_e127.wyzw + vec4<f32>(0.5f, -0.49803922f, 2f, 1f).yyyy);
    r0_.x = _e135.x;
    r0_.y = _e135.y;
    let _e142 = r0_;
    let _e145 = c[5];
    let _e147 = (_e142 * _e145.xxxx);
    r0_.x = _e147.x;
    r0_.y = _e147.y;
    let _e154 = r0_;
    let _e156 = r0_;
    let _e157 = (_e154 + _e156);
    r0_.x = _e157.x;
    r0_.y = _e157.y;
    let _e164 = v3_;
    let _e169 = textureSample(t0_, s0_, _e164.xy);
    r1_ = _e169;
    let _e172 = r1_;
    let _e180 = (_e172.xywy + vec4<f32>(0.5f, -0.49803922f, 2f, 1f).yyyy);
    r0_.z = _e180.z;
    r0_.w = _e180.w;
    let _e187 = r0_;
    let _e196 = r0_;
    let _e198 = ((_e187.zwzw * vec4<f32>(0.5f, -0.49803922f, 2f, 1f).zzzz) + _e196);
    r0_.x = _e198.x;
    r0_.y = _e198.y;
    let _e205 = r0_;
    let _e208 = r0_;
    r0_.z = ((_e205.xxxx * -(_e208.xxxx)) + vec4<f32>(0.5f, -0.49803922f, 2f, 1f).wwww).z;
    let _e223 = r0_;
    let _e226 = r0_;
    let _e230 = r0_;
    r0_.z = ((_e223.yyyy * -(_e226.yyyy)) + _e230.zzzz).z;
    let _e238 = r0_;
    r1_.x = max(_e238.zzzz, vec4<f32>(0f, 8f, 0.0866434f, 0f).xxxx).x;
    let _e251 = r1_;
    r0_.z = vec4(inverseSqrt(abs(_e251.xxxx.w))).z;
    let _e261 = r0_;
    r0_.z = vec4((1f / _e261.zzzz.w)).z;
    let _e271 = r0_;
    let _e274 = v2_;
    let _e275 = (_e271.yyyy * _e274);
    r1_.x = _e275.x;
    r1_.y = _e275.y;
    r1_.z = _e275.z;
    let _e284 = v1_;
    let _e287 = r0_;
    let _e290 = r1_;
    let _e293 = ((_e284.xyzz * _e287.xxxx) + _e290.xyzz);
    r0_.x = _e293.x;
    r0_.y = _e293.y;
    r0_.w = _e293.w;
    let _e302 = vFace;
    let _e304 = v0_;
    let _e307 = v0_;
    let _e311 = select(_e307, -(_e304), (_e302 >= vec4(0f)));
    r1_.x = _e311.x;
    r1_.y = _e311.y;
    r1_.z = _e311.z;
    let _e320 = r1_;
    let _e322 = r0_;
    let _e325 = r0_;
    let _e328 = ((_e320 * _e322.zzzz) + _e325.xyww);
    r0_.x = _e328.x;
    r0_.y = _e328.y;
    r0_.z = _e328.z;
    let _e337 = r0_;
    let _e344 = _e337.xyz;
    let _e348 = (_e337 * vec4(inverseSqrt(dot(_e344, _e344))));
    r1_.x = _e348.x;
    r1_.y = _e348.y;
    r1_.z = _e348.z;
    let _e357 = r1_;
    let _e361 = c[2];
    let _e362 = (_e357.yyyy * _e361);
    r0_.x = _e362.x;
    r0_.y = _e362.y;
    r0_.z = _e362.z;
    let _e371 = r1_;
    let _e375 = c[1];
    let _e377 = r0_;
    let _e379 = ((_e371.xxxx * _e375) + _e377);
    r0_.x = _e379.x;
    r0_.y = _e379.y;
    r0_.z = _e379.z;
    let _e388 = r1_;
    let _e392 = c[3];
    let _e394 = r0_;
    let _e396 = ((_e388.zzzz * _e392) + _e394);
    r0_.x = _e396.x;
    r0_.y = _e396.y;
    r0_.z = _e396.z;
    let _e405 = r0_;
    r0_.z = ((_e405.zzzz * vec4<f32>(0f, 8f, 0.0866434f, 0f).yyyy) + vec4<f32>(0f, 8f, 0.0866434f, 0f).yyyy).z;
    let _e425 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e425.zzzz.w))).z;
    let _e435 = r0_;
    let _e437 = r0_;
    let _e446 = ((_e435 * _e437.zzzz) + vec4<f32>(0.5f, -0.49803922f, 2f, 1f).xxxx);
    oC0_.x = _e446.x;
    oC0_.y = _e446.y;
    let _e454 = c[6];
    r0_.x = vec4(log2(abs(_e454.wwww.w))).x;
    let _e464 = r0_;
    oC0_.z = saturate((_e464.xxxx * vec4<f32>(0f, 8f, 0.0866434f, 0f).zzzz)).z;
    let _e479 = c[8];
    oC0_.w = _e479.xxxx.w;
    let _e485 = oC0_;
    return Output(_e485);
}
