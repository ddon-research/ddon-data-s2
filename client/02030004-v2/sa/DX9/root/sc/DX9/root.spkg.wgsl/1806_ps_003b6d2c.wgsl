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
    let _e32 = c[4];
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
    let _e60 = c[3];
    r0_.y = (_e56.wwww * _e60.wwww).y;
    let _e67 = r0_;
    let _e71 = c[1];
    r0_.y = (_e67.yyyy * _e71.xxxx).y;
    let _e78 = r0_;
    let _e81 = v1_;
    let _e84 = r0_;
    r0_.x = ((_e78.yyyy * _e81.wwww) + -(_e84.xxxx)).x;
    let _e93 = r0_;
    let _e96 = v1_;
    let _e100 = c[4];
    r0_.y = saturate(((_e93.yyyy * _e96.wwww) + _e100.zzzz)).y;
    let _e109 = r0_;
    let _e113 = c[5];
    r1_ = (_e109.yyyy + -(_e113.zzzz));
    let _e119 = r1_;
    if ((((_e119.x < 0f) || (_e119.y < 0f)) || (_e119.z < 0f)) || (_e119.w < 0f)) {
        discard;
    }
    let _e133 = r0_;
    let _e137 = c[4];
    r0_.x = (_e133.xxxx + -(_e137.zzzz)).x;
    let _e145 = r0_;
    r0_ = (_e145.xxxx + vec4<f32>(0.5f, 1f, 0f, 0f).yyyy);
    let _e156 = r0_;
    if ((((_e156.x < 0f) || (_e156.y < 0f)) || (_e156.z < 0f)) || (_e156.w < 0f)) {
        discard;
    }
    let _e170 = v2_;
    let _e175 = textureSample(t0_, s0_, _e170.xy);
    r0_ = _e175;
    let _e178 = r0_;
    let _e181 = r0_;
    r0_.x = (_e178.xxxx * _e181.xxxx).x;
    let _e188 = r0_;
    let _e192 = c[2];
    r0_.x = (_e188.xxxx * _e192.xxxx).x;
    let _e199 = v0_;
    r0_.y = vec4((1f / _e199.yyyy.w)).y;
    let _e209 = v0_;
    let _e212 = r0_;
    let _e215 = r0_;
    r0_.x = ((_e209.xxxx * _e212.yyyy) + _e215.xxxx).x;
    let _e223 = r0_;
    let _e225 = dpdx(_e223.xxxx);
    r0_.y = _e225.y;
    let _e230 = r0_;
    let _e232 = dpdy(_e230.xxxx);
    r0_.z = _e232.z;
    let _e237 = r0_;
    let _e241 = r0_;
    r0_.y = (abs(_e237.zzzz) + abs(_e241.yyyy)).y;
    let _e249 = r0_;
    let _e253 = c[5];
    let _e256 = r0_;
    r0_.x = ((_e249.yyyy * _e253.yyyy) + _e256.xxxx).x;
    let _e264 = r0_;
    let _e267 = r0_;
    oC0_.y = (_e264.xxxx * _e267.xxxx).y;
    let _e278 = vec4<f32>(0.5f, 1f, 0f, 0f).xyzy;
    oC0_.z = _e278.z;
    oC0_.w = _e278.w;
    let _e285 = r0_;
    oC0_.x = _e285.xxxx.x;
    let _e291 = r0_;
    oDepth.x = _e291.xxxx.x;
    let _e297 = oC0_;
    let _e299 = oDepth;
    return Output(_e297, _e299.x);
}
