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
var<private> vFace: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @location(7) in_v5_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e28 = v5_;
    let _e33 = textureSample(t1_, s1_, _e28.xy);
    r0_ = _e33;
    let _e36 = r0_;
    let _e39 = v0_;
    r0_.x = (_e36.wwww * _e39.wwww).x;
    let _e47 = c[10];
    let _e50 = v2_;
    let _e52 = (_e47.yyyy * _e50.xxyz);
    r0_.y = _e52.y;
    r0_.z = _e52.z;
    r0_.w = _e52.w;
    let _e62 = c[9];
    r1_.x = _e62.x;
    r1_.y = _e62.y;
    r1_.z = _e62.z;
    let _e71 = r1_;
    let _e75 = c[10];
    let _e78 = r0_;
    let _e80 = ((_e71.xxyz * _e75.xxxx) + _e78);
    r0_.y = _e80.y;
    r0_.z = _e80.z;
    r0_.w = _e80.w;
    let _e89 = r0_;
    let _e92 = c[9];
    let _e95 = (_e89 + -(_e92.xxyz));
    r0_.y = _e95.y;
    r0_.z = _e95.z;
    r0_.w = _e95.w;
    let _e104 = r0_;
    let _e108 = c[8];
    r1_ = vec4(dot(_e104.yzww.xyz, _e108.xyz));
    let _e115 = r1_;
    if ((((_e115.x < 0f) || (_e115.y < 0f)) || (_e115.z < 0f)) || (_e115.w < 0f)) {
        discard;
    }
    r1_.x = vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).xxxx.x;
    let _e138 = r0_;
    let _e142 = c[6];
    let _e145 = r1_;
    r0_.x = saturate(((_e138.xxxx * _e142.wwww) + _e145.xxxx)).x;
    let _e154 = r0_;
    let _e159 = c[4];
    r0_.y = (-(_e154.xxxx) + _e159.xxxx).y;
    let _e166 = r0_;
    r1_ = select(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).zzzz, vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy, (_e166.yyyy >= vec4(0f)));
    let _e186 = r1_;
    if ((((_e186.x < 0f) || (_e186.y < 0f)) || (_e186.z < 0f)) || (_e186.w < 0f)) {
        discard;
    }
    let _e206 = vPos;
    let _e208 = (vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww + _e206.xxyw);
    r0_.y = _e208.y;
    r0_.z = _e208.z;
    let _e215 = r0_;
    let _e218 = c[11];
    let _e220 = (_e215 * _e218.xxyw);
    r0_.y = _e220.y;
    r0_.z = _e220.z;
    let _e227 = r0_;
    let _e228 = _e227.yzzw;
    let _e233 = textureSample(t2_, s2_, _e228.xy);
    r1_ = _e233;
    let _e236 = r0_;
    let _e240 = c[5];
    let _e243 = r1_;
    r0_.x = ((_e236.xxxx * _e240.xxxx) + -(_e243.xxxx)).x;
    let _e252 = r0_;
    let _e256 = c[11];
    r0_.x = (_e252.xxxx + -(_e256.zzzz)).x;
    let _e264 = r0_;
    r0_ = (_e264.xxxx + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy));
    let _e276 = r0_;
    if ((((_e276.x < 0f) || (_e276.y < 0f)) || (_e276.z < 0f)) || (_e276.w < 0f)) {
        discard;
    }
    let _e290 = vFace;
    let _e292 = v1_;
    let _e295 = v1_;
    let _e299 = select(_e295, -(_e292), (_e290 >= vec4(0f)));
    r0_.x = _e299.x;
    r0_.y = _e299.y;
    r0_.z = _e299.z;
    let _e308 = v5_;
    let _e313 = textureSample(t0_, s0_, _e308.xy);
    r1_ = _e313;
    let _e316 = r1_;
    let _e324 = (_e316.wyzw + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).xxxx);
    r1_.x = _e324.x;
    r1_.y = _e324.y;
    let _e331 = r1_;
    let _e333 = r1_;
    let _e334 = (_e331 + _e333);
    r1_.x = _e334.x;
    r1_.y = _e334.y;
    let _e341 = r1_;
    let _e344 = r1_;
    r0_.w = ((_e341.xxxx * -(_e344.xxxx)) + -(vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).yyyy)).w;
    let _e360 = r1_;
    let _e363 = r1_;
    let _e367 = r0_;
    r0_.w = ((_e360.yyyy * -(_e363.yyyy)) + _e367.wwww).w;
    let _e375 = r0_;
    r1_.z = (-(_e375.wwww) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).yyyy).z;
    let _e389 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e389.wwww.w))).w;
    let _e399 = r0_;
    r0_.w = vec4((1f / _e399.wwww.w)).w;
    let _e409 = r1_;
    let _e418 = r0_;
    r0_.w = select(_e418.wwww, vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).zzzz, (_e409.zzzz >= vec4(0f))).w;
    let _e428 = r1_;
    let _e431 = v4_;
    let _e433 = (_e428.yyyy * _e431.xxyz);
    r1_.y = _e433.y;
    r1_.z = _e433.z;
    r1_.w = _e433.w;
    let _e442 = v3_;
    let _e444 = r1_;
    let _e447 = r1_;
    let _e450 = ((_e442 * _e444.xxxx) + _e447.yzww);
    r1_.x = _e450.x;
    r1_.y = _e450.y;
    r1_.z = _e450.z;
    let _e459 = r0_;
    let _e461 = r0_;
    let _e464 = r1_;
    let _e466 = ((_e459 * _e461.wwww) + _e464);
    r0_.x = _e466.x;
    r0_.y = _e466.y;
    r0_.z = _e466.z;
    let _e475 = r0_;
    let _e482 = _e475.xyz;
    let _e486 = (_e475 * vec4(inverseSqrt(dot(_e482, _e482))));
    r1_.x = _e486.x;
    r1_.y = _e486.y;
    r1_.z = _e486.z;
    let _e495 = r1_;
    let _e499 = c[2];
    let _e500 = (_e495.yyyy * _e499);
    r0_.x = _e500.x;
    r0_.y = _e500.y;
    r0_.z = _e500.z;
    let _e509 = r1_;
    let _e513 = c[1];
    let _e515 = r0_;
    let _e517 = ((_e509.xxxx * _e513) + _e515);
    r0_.x = _e517.x;
    r0_.y = _e517.y;
    r0_.z = _e517.z;
    let _e526 = r1_;
    let _e530 = c[3];
    let _e532 = r0_;
    let _e534 = ((_e526.zzzz * _e530) + _e532);
    r0_.x = _e534.x;
    r0_.y = _e534.y;
    r0_.z = _e534.z;
    let _e543 = r0_;
    r0_.z = ((_e543.zzzz * vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww) + vec4<f32>(-0.49803922f, 0.0001f, 0.01f, 8f).wwww).z;
    let _e563 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e563.zzzz.w))).z;
    let _e573 = r0_;
    let _e575 = r0_;
    let _e584 = ((_e573 * _e575.zzzz) + vec4<f32>(-0.0019607844f, -1f, -0f, 0.5f).wwww);
    oC0_.x = _e584.x;
    oC0_.y = _e584.y;
    let _e592 = c[7];
    r0_.x = vec4(log2(abs(_e592.wwww.w))).x;
    let _e602 = r0_;
    oC0_.z = saturate((_e602.xxxx * vec4<f32>(0.0866434f, 0.5019608f, 0f, 0f).xxxx)).z;
    r0_.y = vec4<f32>(0.0866434f, 0.5019608f, 0f, 0f).yyyy.y;
    let _e625 = r0_;
    let _e629 = c[12];
    oC0_.w = (_e625.yyyy + _e629.xxxx).w;
    let _e636 = oC0_;
    return Output(_e636);
}
