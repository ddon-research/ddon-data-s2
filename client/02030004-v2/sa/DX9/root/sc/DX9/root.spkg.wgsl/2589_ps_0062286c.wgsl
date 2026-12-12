struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e18 = c[2];
    let _e21 = c[2];
    r0_.x = vec4(dot(_e18.xyz, _e21.xyz)).x;
    let _e30 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e30.xxxx.w))).x;
    let _e40 = r0_;
    let _e44 = c[2];
    let _e45 = (_e40.xxxx * _e44);
    r0_.x = _e45.x;
    r0_.y = _e45.y;
    let _e52 = r0_;
    let _e66 = ((_e52 * vec4<f32>(0.5f, 1f, -1f, -0f).xxxx) + vec4<f32>(0.5f, 1f, -1f, -0f).xxxx);
    r0_.x = _e66.x;
    r0_.y = _e66.y;
    let _e73 = r0_;
    r0_.z = (-(_e73.yyyy) + vec4<f32>(0.5f, 1f, -1f, -0f).yyyy).z;
    let _e87 = r0_;
    let _e88 = _e87.xzzw;
    let _e93 = textureSample(t0_, s0_, _e88.xy);
    r0_ = _e93;
    let _e96 = v3_;
    let _e101 = textureSample(t1_, s1_, _e96.xy);
    r1_ = _e101;
    let _e104 = r1_;
    let _e108 = c[6];
    r1_ = (_e104.yyyy + -(_e108.wwww));
    let _e114 = r1_;
    if ((((_e114.x < 0f) || (_e114.y < 0f)) || (_e114.z < 0f)) || (_e114.w < 0f)) {
        discard;
    }
    let _e128 = r0_;
    let _e131 = v1_;
    r0_.x = (_e128.wwww * _e131.wwww).x;
    let _e138 = r0_;
    let _e142 = c[5];
    r0_.y = (_e138.xxxx * _e142.wwww).y;
    let _e150 = c[5];
    r0_.w = _e150.wwww.w;
    let _e156 = r0_;
    let _e159 = r0_;
    let _e164 = c[3];
    r0_.x = ((_e156.xxxx * -(_e159.wwww)) + _e164.xxxx).x;
    let _e172 = r0_;
    r1_ = select(vec4<f32>(0.5f, 1f, -1f, -0f).wwww, vec4<f32>(0.5f, 1f, -1f, -0f).zzzz, (_e172.xxxx >= vec4(0f)));
    let _e192 = r1_;
    if ((((_e192.x < 0f) || (_e192.y < 0f)) || (_e192.z < 0f)) || (_e192.w < 0f)) {
        discard;
    }
    let _e212 = vPos;
    let _e214 = (vec4<f32>(0.5f, 1f, -1f, -0f).xxxx + _e212.xyyw);
    r0_.x = _e214.x;
    r0_.z = _e214.z;
    let _e221 = r0_;
    let _e224 = c[7];
    let _e226 = (_e221 * _e224.xyyw);
    r0_.x = _e226.x;
    r0_.z = _e226.z;
    let _e233 = r0_;
    let _e234 = _e233.xzzw;
    let _e239 = textureSample(t2_, s2_, _e234.xy);
    r1_ = _e239;
    let _e242 = r0_;
    let _e246 = c[4];
    let _e249 = r1_;
    r0_.x = ((_e242.yyyy * _e246.xxxx) + -(_e249.xxxx)).x;
    let _e258 = r0_;
    let _e262 = c[7];
    r0_.x = (_e258.xxxx + -(_e262.zzzz)).x;
    let _e270 = r0_;
    r1_ = (_e270.xxxx + vec4<f32>(0.5f, 1f, -1f, -0f).yyyy);
    let _e281 = r1_;
    if ((((_e281.x < 0f) || (_e281.y < 0f)) || (_e281.z < 0f)) || (_e281.w < 0f)) {
        discard;
    }
    let _e296 = c[7];
    r0_.z = _e296.zzzz.z;
    let _e302 = r0_;
    let _e306 = c[4];
    let _e309 = r0_;
    r0_.x = saturate(((_e302.yyyy * _e306.xxxx) + _e309.zzzz)).x;
    let _e318 = v0_;
    r0_.y = vec4((1f / _e318.yyyy.w)).y;
    let _e328 = r0_;
    let _e331 = v0_;
    r0_.y = (_e328.yyyy * _e331.xxxx).y;
    let _e338 = r0_;
    let _e342 = c[8];
    r1_ = (_e338.xxxx + -(_e342.zzzz));
    let _e348 = r1_;
    if ((((_e348.x < 0f) || (_e348.y < 0f)) || (_e348.z < 0f)) || (_e348.w < 0f)) {
        discard;
    }
    let _e362 = r0_;
    let _e364 = dpdx(_e362.yyyy);
    r0_.x = _e364.x;
    let _e369 = r0_;
    let _e371 = dpdy(_e369.yyyy);
    r0_.z = _e371.z;
    let _e376 = r0_;
    let _e380 = r0_;
    r0_.x = (abs(_e376.zzzz) + abs(_e380.xxxx)).x;
    let _e388 = r0_;
    let _e392 = c[8];
    let _e395 = r0_;
    r0_.x = ((_e388.xxxx * _e392.yyyy) + _e395.yyyy).x;
    let _e404 = c[9];
    let _e407 = v2_;
    let _e410 = (_e404.xxyz + -(_e407.xxyz));
    r0_.y = _e410.y;
    r0_.z = _e410.z;
    r0_.w = _e410.w;
    let _e419 = r0_;
    let _e422 = r0_;
    r0_.y = vec4(dot(_e419.yzww.xyz, _e422.yzww.xyz)).y;
    let _e432 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e432.yyyy.w))).y;
    let _e442 = r0_;
    r0_.y = vec4((1f / _e442.yyyy.w)).y;
    let _e452 = r0_;
    let _e456 = c[9];
    r0_.y = (_e452.yyyy * _e456.wwww).y;
    let _e463 = r0_;
    let _e467 = c[10];
    r0_.y = (_e463.yyyy * _e467.yyyy).y;
    let _e474 = r0_;
    let _e478 = c[10];
    let _e481 = r0_;
    r0_.x = ((_e474.xxxx * _e478.xxxx) + _e481.yyyy).x;
    let _e489 = r0_;
    let _e492 = r0_;
    r0_.y = (_e489.xxxx * _e492.xxxx).y;
    let _e499 = r0_;
    oC0_.x = _e499.x;
    oC0_.y = _e499.y;
    let _e511 = -(vec4<f32>(0.5f, 1f, -1f, -0f).xywz);
    oC0_.z = _e511.z;
    oC0_.w = _e511.w;
    let _e518 = oC0_;
    return Output(_e518);
}
