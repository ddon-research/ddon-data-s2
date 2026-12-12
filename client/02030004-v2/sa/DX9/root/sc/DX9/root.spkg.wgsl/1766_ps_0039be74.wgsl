struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e19 = vPos;
    let _e20 = (vec4<f32>(0.5f, 1f, 255f, 65025f).xxxx + _e19);
    r0_.x = _e20.x;
    r0_.y = _e20.y;
    let _e27 = r0_;
    let _e30 = c[3];
    let _e31 = (_e27 * _e30);
    r0_.x = _e31.x;
    r0_.y = _e31.y;
    let _e38 = r0_;
    let _e43 = textureSample(t0_, s0_, _e38.xy);
    r0_ = _e43;
    let _e47 = c[2];
    let _e50 = v1_;
    let _e53 = r0_;
    r0_.x = ((_e47.xxxx * _e50.wwww) + -(_e53.xxxx)).x;
    let _e62 = r0_;
    let _e66 = c[3];
    r0_.x = (_e62.xxxx + -(_e66.zzzz)).x;
    let _e74 = r0_;
    r0_ = (_e74.xxxx + vec4<f32>(0.5f, 1f, 255f, 65025f).yyyy);
    let _e85 = r0_;
    if ((((_e85.x < 0f) || (_e85.y < 0f)) || (_e85.z < 0f)) || (_e85.w < 0f)) {
        discard;
    }
    let _e99 = v0_;
    r0_.x = vec4((1f / _e99.yyyy.w)).x;
    let _e109 = r0_;
    let _e112 = v0_;
    r0_.x = (_e109.xxxx * _e112.xxxx).x;
    let _e119 = r0_;
    let _e127 = (_e119.xxxx * vec4<f32>(0.5f, 1f, 255f, 65025f).yzww);
    r0_.x = _e127.x;
    r0_.y = _e127.y;
    r0_.z = _e127.z;
    let _e136 = r0_;
    let _e137 = fract(_e136);
    r0_.x = _e137.x;
    r0_.y = _e137.y;
    r0_.z = _e137.z;
    let _e146 = r0_;
    let _e156 = r0_;
    let _e158 = ((_e146.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e156);
    oC0_.x = _e158.x;
    oC0_.y = _e158.y;
    oC0_.z = _e158.z;
    let _e168 = c[1];
    oC0_.w = _e168.yyyy.w;
    let _e174 = oC0_;
    return Output(_e174);
}
