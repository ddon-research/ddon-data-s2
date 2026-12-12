struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @builtin(frag_depth) out_9_0_: f32,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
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
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;
var<private> oDepth: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e21 = vPos;
    let _e22 = (vec4<f32>(0.5f, 1f, 0f, 0f).xxxx + _e21);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    let _e29 = r0_;
    let _e32 = c[5];
    let _e33 = (_e29 * _e32);
    r0_.x = _e33.x;
    r0_.y = _e33.y;
    let _e40 = r0_;
    let _e45 = textureSample(t2_, s2_, _e40.xy);
    r0_ = _e45;
    let _e48 = v2_;
    let _e53 = textureSample(t1_, s1_, _e48.xy);
    r1_ = _e53;
    let _e56 = r1_;
    let _e59 = v1_;
    r0_.y = (_e56.wwww * _e59.wwww).y;
    let _e66 = r0_;
    let _e70 = c[4];
    r0_.y = (_e66.yyyy * _e70.wwww).y;
    let _e77 = r0_;
    let _e81 = c[1];
    let _e84 = r0_;
    r0_.x = ((_e77.yyyy * _e81.xxxx) + -(_e84.xxxx)).x;
    let _e94 = c[5];
    r0_.z = _e94.zzzz.z;
    let _e100 = r0_;
    let _e104 = c[1];
    let _e107 = r0_;
    r0_.y = saturate(((_e100.yyyy * _e104.xxxx) + _e107.zzzz)).y;
    let _e116 = r0_;
    let _e120 = c[2];
    r1_ = (_e116.yyyy + -(_e120.zzzz));
    let _e126 = r1_;
    if ((((_e126.x < 0f) || (_e126.y < 0f)) || (_e126.z < 0f)) || (_e126.w < 0f)) {
        discard;
    }
    let _e140 = r0_;
    let _e144 = c[5];
    r0_.x = (_e140.xxxx + -(_e144.zzzz)).x;
    let _e152 = r0_;
    r0_ = (_e152.xxxx + vec4<f32>(0.5f, 1f, 0f, 0f).yyyy);
    let _e163 = r0_;
    if ((((_e163.x < 0f) || (_e163.y < 0f)) || (_e163.z < 0f)) || (_e163.w < 0f)) {
        discard;
    }
    let _e177 = v2_;
    let _e182 = textureSample(t0_, s0_, _e177.xy);
    r0_ = _e182;
    let _e185 = r0_;
    let _e188 = r0_;
    r0_.x = (_e185.xxxx * _e188.xxxx).x;
    let _e195 = r0_;
    let _e199 = c[3];
    r0_.x = (_e195.xxxx * _e199.xxxx).x;
    let _e206 = v0_;
    r0_.y = vec4((1f / _e206.yyyy.w)).y;
    let _e216 = v0_;
    let _e219 = r0_;
    let _e222 = r0_;
    r0_.x = ((_e216.xxxx * _e219.yyyy) + _e222.xxxx).x;
    let _e230 = r0_;
    let _e232 = dpdx(_e230.xxxx);
    r0_.y = _e232.y;
    let _e237 = r0_;
    let _e239 = dpdy(_e237.xxxx);
    r0_.z = _e239.z;
    let _e244 = r0_;
    let _e248 = r0_;
    r0_.y = (abs(_e244.zzzz) + abs(_e248.yyyy)).y;
    let _e256 = r0_;
    let _e260 = c[2];
    let _e263 = r0_;
    r0_.x = ((_e256.yyyy * _e260.yyyy) + _e263.xxxx).x;
    let _e271 = r0_;
    let _e274 = r0_;
    oC0_.y = (_e271.xxxx * _e274.xxxx).y;
    let _e285 = vec4<f32>(0.5f, 1f, 0f, 0f).xyzy;
    oC0_.z = _e285.z;
    oC0_.w = _e285.w;
    let _e292 = r0_;
    oC0_.x = _e292.xxxx.x;
    let _e298 = r0_;
    oDepth.x = _e298.xxxx.x;
    let _e304 = oC0_;
    let _e306 = oDepth;
    return Output(_e304, _e306.x);
}
