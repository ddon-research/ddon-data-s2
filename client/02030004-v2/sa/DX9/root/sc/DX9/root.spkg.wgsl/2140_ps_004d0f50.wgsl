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
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;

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
    let _e43 = c[7];
    let _e44 = (_e40 * _e43);
    r0_.x = _e44.x;
    r0_.y = _e44.y;
    let _e51 = r0_;
    let _e56 = textureSample(t2_, s2_, _e51.xy);
    r0_ = _e56;
    let _e59 = v4_;
    let _e64 = textureSample(t1_, s1_, _e59.xy);
    r1_ = _e64;
    let _e67 = r1_;
    let _e70 = v0_;
    r0_.y = (_e67.wwww * _e70.wwww).y;
    let _e77 = r0_;
    let _e81 = c[6];
    r0_.y = (_e77.yyyy * _e81.wwww).y;
    let _e88 = r0_;
    let _e92 = c[4];
    let _e95 = r0_;
    r0_.x = ((_e88.yyyy * _e92.xxxx) + -(_e95.xxxx)).x;
    let _e105 = c[7];
    r0_.z = _e105.zzzz.z;
    let _e111 = r0_;
    let _e115 = c[4];
    let _e118 = r0_;
    oC0_.w = saturate(((_e111.yyyy * _e115.xxxx) + _e118.zzzz)).w;
    let _e127 = r0_;
    let _e131 = c[7];
    r0_.x = (_e127.xxxx + -(_e131.zzzz)).x;
    let _e139 = r0_;
    r0_ = (_e139.xxxx + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz);
    let _e150 = r0_;
    if ((((_e150.x < 0f) || (_e150.y < 0f)) || (_e150.z < 0f)) || (_e150.w < 0f)) {
        discard;
    }
    let _e164 = v4_;
    let _e169 = textureSample(t0_, s0_, _e164.xy);
    r0_ = _e169;
    let _e172 = r0_;
    let _e180 = (_e172.wyzw + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).yyyy);
    r0_.x = _e180.x;
    r0_.y = _e180.y;
    let _e187 = r0_;
    let _e189 = r0_;
    let _e190 = (_e187 + _e189);
    r0_.x = _e190.x;
    r0_.y = _e190.y;
    let _e197 = r0_;
    let _e200 = r0_;
    r0_.z = ((_e197.xxxx * -(_e200.xxxx)) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz).z;
    let _e215 = r0_;
    let _e218 = r0_;
    let _e222 = r0_;
    r0_.z = ((_e215.yyyy * -(_e218.yyyy)) + _e222.zzzz).z;
    let _e230 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e230.zzzz.w))).w;
    let _e240 = r0_;
    r0_.z = (-(_e240.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).wwww).z;
    let _e254 = r0_;
    r0_.w = vec4((1f / _e254.wwww.w)).w;
    let _e264 = r0_;
    let _e273 = r0_;
    r0_.z = select(_e273.wwww, vec4<f32>(0.01f, 8f, 0.0866434f, 0f).xxxx, (_e264.zzzz >= vec4(0f))).z;
    let _e283 = vFace;
    let _e285 = v1_;
    let _e288 = v1_;
    let _e292 = select(_e288, -(_e285), (_e283 >= vec4(0f)));
    r1_.x = _e292.x;
    r1_.y = _e292.y;
    r1_.z = _e292.z;
    let _e301 = r0_;
    let _e304 = v3_;
    let _e305 = (_e301.yyyy * _e304);
    r2_.x = _e305.x;
    r2_.y = _e305.y;
    r2_.z = _e305.z;
    let _e314 = v2_;
    let _e317 = r0_;
    let _e320 = r2_;
    let _e323 = ((_e314.xyzz * _e317.xxxx) + _e320.xyzz);
    r0_.x = _e323.x;
    r0_.y = _e323.y;
    r0_.w = _e323.w;
    let _e332 = r1_;
    let _e334 = r0_;
    let _e337 = r0_;
    let _e340 = ((_e332 * _e334.zzzz) + _e337.xyww);
    r0_.x = _e340.x;
    r0_.y = _e340.y;
    r0_.z = _e340.z;
    let _e349 = r0_;
    let _e356 = _e349.xyz;
    let _e360 = (_e349 * vec4(inverseSqrt(dot(_e356, _e356))));
    r1_.x = _e360.x;
    r1_.y = _e360.y;
    r1_.z = _e360.z;
    let _e369 = r1_;
    let _e373 = c[2];
    let _e374 = (_e369.yyyy * _e373);
    r0_.x = _e374.x;
    r0_.y = _e374.y;
    r0_.z = _e374.z;
    let _e383 = r1_;
    let _e387 = c[1];
    let _e389 = r0_;
    let _e391 = ((_e383.xxxx * _e387) + _e389);
    r0_.x = _e391.x;
    r0_.y = _e391.y;
    r0_.z = _e391.z;
    let _e400 = r1_;
    let _e404 = c[3];
    let _e406 = r0_;
    let _e408 = ((_e400.zzzz * _e404) + _e406);
    r0_.x = _e408.x;
    r0_.y = _e408.y;
    r0_.z = _e408.z;
    let _e417 = r0_;
    r0_.z = ((_e417.zzzz * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy) + vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy).z;
    let _e437 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e437.zzzz.w))).z;
    let _e447 = r0_;
    let _e449 = r0_;
    let _e458 = ((_e447 * _e449.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx);
    oC0_.x = _e458.x;
    oC0_.y = _e458.y;
    let _e466 = c[5];
    r0_.x = vec4(log2(abs(_e466.wwww.w))).x;
    let _e476 = r0_;
    oC0_.z = saturate((_e476.xxxx * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).zzzz)).z;
    let _e490 = oC0_;
    return Output(_e490);
}
