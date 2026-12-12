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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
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
    let _e27 = c[3];
    r0_.x = (_e23.wwww * _e27.wwww).x;
    let _e34 = r0_;
    let _e38 = c[2];
    r0_.x = (_e34.xxxx * _e38.xxxx).x;
    let _e51 = vPos;
    let _e53 = (vec4<f32>(0.5f, 1f, 255f, 65025f).xxxx + _e51.xxyw);
    r0_.y = _e53.y;
    r0_.z = _e53.z;
    let _e60 = r0_;
    let _e63 = c[4];
    let _e65 = (_e60 * _e63.xxyw);
    r0_.y = _e65.y;
    r0_.z = _e65.z;
    let _e72 = r0_;
    let _e73 = _e72.yzzw;
    let _e78 = textureSample(t1_, s1_, _e73.xy);
    r1_ = _e78;
    let _e81 = r0_;
    let _e84 = v1_;
    let _e87 = r1_;
    r0_.x = ((_e81.xxxx * _e84.wwww) + -(_e87.xxxx)).x;
    let _e96 = r0_;
    let _e100 = c[4];
    r0_.x = (_e96.xxxx + -(_e100.zzzz)).x;
    let _e108 = r0_;
    r0_ = (_e108.xxxx + vec4<f32>(0.5f, 1f, 255f, 65025f).yyyy);
    let _e119 = r0_;
    if ((((_e119.x < 0f) || (_e119.y < 0f)) || (_e119.z < 0f)) || (_e119.w < 0f)) {
        discard;
    }
    let _e133 = v0_;
    r0_.x = vec4((1f / _e133.yyyy.w)).x;
    let _e143 = r0_;
    let _e146 = v0_;
    r0_.x = (_e143.xxxx * _e146.xxxx).x;
    let _e153 = r0_;
    let _e161 = (_e153.xxxx * vec4<f32>(0.5f, 1f, 255f, 65025f).yzww);
    r0_.x = _e161.x;
    r0_.y = _e161.y;
    r0_.z = _e161.z;
    let _e170 = r0_;
    let _e171 = fract(_e170);
    r0_.x = _e171.x;
    r0_.y = _e171.y;
    r0_.z = _e171.z;
    let _e180 = r0_;
    let _e190 = r0_;
    let _e192 = ((_e180.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e190);
    oC0_.x = _e192.x;
    oC0_.y = _e192.y;
    oC0_.z = _e192.z;
    let _e202 = c[1];
    oC0_.w = _e202.yyyy.w;
    let _e208 = oC0_;
    return Output(_e208);
}
