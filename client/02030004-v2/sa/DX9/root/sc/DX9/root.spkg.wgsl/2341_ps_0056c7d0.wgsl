struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @location(1) out_8_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
var<private> v6_: vec4<f32>;
var<private> vFace: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;
var<private> oC1_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @location(5) in_v4_: vec4<f32>, @location(6) in_v5_: vec4<f32>, @location(7) in_v6_: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    v6_ = in_v6_;
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e22 = v6_;
    let _e27 = textureSample(t1_, s1_, _e22.xy);
    r0_ = _e27;
    let _e30 = v6_;
    let _e35 = textureSample(t2_, s2_, _e30.xy);
    r1_ = _e35;
    let _e38 = r1_;
    let _e42 = c[8];
    r1_ = (_e38.yyyy + -(_e42.wwww));
    let _e48 = r1_;
    if ((((_e48.x < 0f) || (_e48.y < 0f)) || (_e48.z < 0f)) || (_e48.w < 0f)) {
        discard;
    }
    let _e62 = r0_;
    let _e65 = v1_;
    r0_.x = (_e62.wwww * _e65.wwww).x;
    let _e73 = c[11];
    let _e76 = v3_;
    let _e78 = (_e73.yyyy * _e76.xxyz);
    r0_.y = _e78.y;
    r0_.z = _e78.z;
    r0_.w = _e78.w;
    let _e88 = c[10];
    r1_.x = _e88.x;
    r1_.y = _e88.y;
    r1_.z = _e88.z;
    let _e97 = r1_;
    let _e101 = c[11];
    let _e104 = r0_;
    let _e106 = ((_e97.xxyz * _e101.xxxx) + _e104);
    r0_.y = _e106.y;
    r0_.z = _e106.z;
    r0_.w = _e106.w;
    let _e115 = r0_;
    let _e118 = c[10];
    let _e121 = (_e115 + -(_e118.xxyz));
    r0_.y = _e121.y;
    r0_.z = _e121.z;
    r0_.w = _e121.w;
    let _e130 = r0_;
    let _e134 = c[9];
    r1_ = vec4(dot(_e130.yzww.xyz, _e134.xyz));
    let _e141 = r1_;
    if ((((_e141.x < 0f) || (_e141.y < 0f)) || (_e141.z < 0f)) || (_e141.w < 0f)) {
        discard;
    }
    let _e156 = c[6];
    r0_.w = _e156.wwww.w;
    let _e162 = r0_;
    let _e165 = r0_;
    let _e170 = c[4];
    r0_.x = ((_e162.xxxx * -(_e165.wwww)) + _e170.xxxx).x;
    let _e178 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, -0.49803922f, 1f).yyyy, vec4<f32>(-1f, -0f, -0.49803922f, 1f).xxxx, (_e178.xxxx >= vec4(0f)));
    let _e198 = r0_;
    if ((((_e198.x < 0f) || (_e198.y < 0f)) || (_e198.z < 0f)) || (_e198.w < 0f)) {
        discard;
    }
    let _e212 = vFace;
    let _e214 = v2_;
    let _e217 = v2_;
    let _e221 = select(_e217, -(_e214), (_e212 >= vec4(0f)));
    r0_.x = _e221.x;
    r0_.y = _e221.y;
    r0_.z = _e221.z;
    let _e230 = v6_;
    let _e235 = textureSample(t0_, s0_, _e230.xy);
    r1_ = _e235;
    let _e238 = r1_;
    let _e246 = (_e238.wyzw + vec4<f32>(-1f, -0f, -0.49803922f, 1f).zzzz);
    r1_.x = _e246.x;
    r1_.y = _e246.y;
    let _e253 = r1_;
    let _e255 = r1_;
    let _e256 = (_e253 + _e255);
    r1_.x = _e256.x;
    r1_.y = _e256.y;
    let _e263 = r1_;
    let _e266 = r1_;
    r0_.w = ((_e263.xxxx * -(_e266.xxxx)) + vec4<f32>(-1f, -0f, -0.49803922f, 1f).wwww).w;
    let _e281 = r1_;
    let _e284 = r1_;
    let _e288 = r0_;
    r0_.w = ((_e281.yyyy * -(_e284.yyyy)) + _e288.wwww).w;
    let _e296 = r0_;
    r1_.z = (-(_e296.wwww) + vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).xxxx).z;
    let _e310 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e310.wwww.w))).w;
    let _e320 = r0_;
    r0_.w = vec4((1f / _e320.wwww.w)).w;
    let _e330 = r1_;
    let _e339 = r0_;
    r0_.w = select(_e339.wwww, vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).yyyy, (_e330.zzzz >= vec4(0f))).w;
    let _e349 = r1_;
    let _e352 = v5_;
    let _e354 = (_e349.yyyy * _e352.xxyz);
    r1_.y = _e354.y;
    r1_.z = _e354.z;
    r1_.w = _e354.w;
    let _e363 = v4_;
    let _e365 = r1_;
    let _e368 = r1_;
    let _e371 = ((_e363 * _e365.xxxx) + _e368.yzww);
    r1_.x = _e371.x;
    r1_.y = _e371.y;
    r1_.z = _e371.z;
    let _e380 = r0_;
    let _e382 = r0_;
    let _e385 = r1_;
    let _e387 = ((_e380 * _e382.wwww) + _e385);
    r0_.x = _e387.x;
    r0_.y = _e387.y;
    r0_.z = _e387.z;
    let _e396 = r0_;
    let _e403 = _e396.xyz;
    let _e407 = (_e396 * vec4(inverseSqrt(dot(_e403, _e403))));
    r1_.x = _e407.x;
    r1_.y = _e407.y;
    r1_.z = _e407.z;
    let _e416 = r1_;
    let _e420 = c[2];
    let _e421 = (_e416.yyyy * _e420);
    r0_.x = _e421.x;
    r0_.y = _e421.y;
    r0_.z = _e421.z;
    let _e430 = r1_;
    let _e434 = c[1];
    let _e436 = r0_;
    let _e438 = ((_e430.xxxx * _e434) + _e436);
    r0_.x = _e438.x;
    r0_.y = _e438.y;
    r0_.z = _e438.z;
    let _e447 = r1_;
    let _e451 = c[3];
    let _e453 = r0_;
    let _e455 = ((_e447.zzzz * _e451) + _e453);
    r0_.x = _e455.x;
    r0_.y = _e455.y;
    r0_.z = _e455.z;
    let _e464 = r0_;
    r0_.z = ((_e464.zzzz * vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).zzzz) + vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).zzzz).z;
    let _e484 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e484.zzzz.w))).z;
    let _e494 = r0_;
    let _e496 = r0_;
    let _e505 = ((_e494 * _e496.zzzz) + vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).wwww);
    r0_.x = _e505.x;
    r0_.y = _e505.y;
    let _e513 = c[7];
    r0_.z = vec4(log2(abs(_e513.wwww.w))).z;
    let _e523 = r0_;
    oC0_.z = saturate((_e523.zzzz * vec4<f32>(0.0866434f, 1f, 255f, 0f).xxxx)).z;
    let _e543 = v0_;
    r0_.z = (vec4<f32>(-1f, -0f, -0.49803922f, 1f).wwww + _e543.yyyy).z;
    let _e550 = r0_;
    r0_.z = vec4(log2(abs(_e550.zzzz.w))).z;
    let _e560 = r0_;
    let _e564 = c[5];
    r0_.z = (_e560.zzzz * _e564.yyyy).z;
    let _e571 = r0_;
    let _e579 = (_e571.zzzz * vec4<f32>(0.0866434f, 1f, 255f, 0f).xyyz);
    r0_.z = _e579.z;
    r0_.w = _e579.w;
    let _e586 = r0_;
    let _e587 = fract(_e586);
    r0_.z = _e587.z;
    r0_.w = _e587.w;
    let _e594 = r0_;
    let _e603 = r0_;
    let _e606 = ((_e594.wwww * -(vec4<f32>(0.003921569f, 0f, 0f, 0f))) + _e603.zwzw);
    oC1_.x = _e606.x;
    oC1_.y = _e606.y;
    let _e614 = c[12];
    oC0_.w = _e614.xxxx.w;
    let _e620 = r0_;
    oC0_.x = _e620.x;
    oC0_.y = _e620.y;
    let _e627 = r0_;
    let _e628 = _e627.xyxy;
    oC1_.z = _e628.z;
    oC1_.w = _e628.w;
    let _e635 = oC0_;
    let _e637 = oC1_;
    return Output(_e635, _e637);
}
