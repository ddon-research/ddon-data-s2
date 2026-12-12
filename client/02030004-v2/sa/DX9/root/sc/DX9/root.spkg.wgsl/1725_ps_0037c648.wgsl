struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e15 = v2_;
    let _e20 = textureSample(t0_, s0_, _e15.xy);
    r0_ = _e20;
    let _e23 = r0_;
    let _e26 = v1_;
    r0_.x = (_e23.wwww * _e26.wwww).x;
    let _e33 = r0_;
    let _e37 = c[3];
    r0_.y = (_e33.xxxx * _e37.wwww).y;
    let _e45 = c[3];
    r0_.w = _e45.wwww.w;
    let _e51 = r0_;
    let _e54 = r0_;
    let _e59 = c[1];
    r0_.x = ((_e51.xxxx * -(_e54.wwww)) + _e59.xxxx).x;
    let _e67 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e67.xxxx >= vec4(0f)));
    let _e87 = r1_;
    if ((((_e87.x < 0f) || (_e87.y < 0f)) || (_e87.z < 0f)) || (_e87.w < 0f)) {
        discard;
    }
    let _e107 = vPos;
    let _e109 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e107.xyyw);
    r0_.x = _e109.x;
    r0_.z = _e109.z;
    let _e116 = r0_;
    let _e119 = c[4];
    let _e121 = (_e116 * _e119.xyyw);
    r0_.x = _e121.x;
    r0_.z = _e121.z;
    let _e128 = r0_;
    let _e129 = _e128.xzzw;
    let _e134 = textureSample(t1_, s1_, _e129.xy);
    r1_ = _e134;
    let _e137 = r0_;
    let _e141 = c[2];
    let _e144 = r1_;
    r0_.x = ((_e137.yyyy * _e141.xxxx) + -(_e144.xxxx)).x;
    let _e153 = r0_;
    let _e157 = c[4];
    r0_.x = (_e153.xxxx + -(_e157.zzzz)).x;
    let _e165 = r0_;
    r0_ = (_e165.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e176 = r0_;
    if ((((_e176.x < 0f) || (_e176.y < 0f)) || (_e176.z < 0f)) || (_e176.w < 0f)) {
        discard;
    }
    let _e190 = v0_;
    r0_.x = vec4((1f / _e190.yyyy.w)).x;
    let _e200 = r0_;
    let _e203 = v0_;
    r0_.x = (_e200.xxxx * _e203.xxxx).x;
    let _e210 = r0_;
    let _e217 = (_e210.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e217.x;
    r0_.y = _e217.y;
    r0_.z = _e217.z;
    let _e226 = r0_;
    let _e227 = fract(_e226);
    r0_.x = _e227.x;
    r0_.y = _e227.y;
    r0_.z = _e227.z;
    let _e236 = r0_;
    let _e246 = r0_;
    let _e248 = ((_e236.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e246);
    oC0_.x = _e248.x;
    oC0_.y = _e248.y;
    oC0_.z = _e248.z;
    let _e258 = c[1];
    oC0_.w = _e258.yyyy.w;
    let _e264 = oC0_;
    return Output(_e264);
}
