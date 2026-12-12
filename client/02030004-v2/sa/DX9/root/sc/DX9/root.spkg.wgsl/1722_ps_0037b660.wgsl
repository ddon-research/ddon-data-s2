struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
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
fn main(@location(0) in_v0_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e17 = vPos;
    let _e18 = (vec4<f32>(0.5f, 1f, 255f, 65025f).xxxx + _e17);
    r0_.x = _e18.x;
    r0_.y = _e18.y;
    let _e25 = r0_;
    let _e28 = c[3];
    let _e29 = (_e25 * _e28);
    r0_.x = _e29.x;
    r0_.y = _e29.y;
    let _e36 = r0_;
    let _e41 = textureSample(t0_, s0_, _e36.xy);
    r0_ = _e41;
    let _e44 = r0_;
    let _e49 = c[2];
    r0_.x = (-(_e44.xxxx) + _e49.xxxx).x;
    let _e56 = r0_;
    let _e60 = c[3];
    r0_.x = (_e56.xxxx + -(_e60.zzzz)).x;
    let _e68 = r0_;
    r0_ = (_e68.xxxx + vec4<f32>(0.5f, 1f, 255f, 65025f).yyyy);
    let _e79 = r0_;
    if ((((_e79.x < 0f) || (_e79.y < 0f)) || (_e79.z < 0f)) || (_e79.w < 0f)) {
        discard;
    }
    let _e93 = v0_;
    r0_.x = vec4((1f / _e93.yyyy.w)).x;
    let _e103 = r0_;
    let _e106 = v0_;
    r0_.x = (_e103.xxxx * _e106.xxxx).x;
    let _e113 = r0_;
    let _e121 = (_e113.xxxx * vec4<f32>(0.5f, 1f, 255f, 65025f).yzww);
    r0_.x = _e121.x;
    r0_.y = _e121.y;
    r0_.z = _e121.z;
    let _e130 = r0_;
    let _e131 = fract(_e130);
    r0_.x = _e131.x;
    r0_.y = _e131.y;
    r0_.z = _e131.z;
    let _e140 = r0_;
    let _e150 = r0_;
    let _e152 = ((_e140.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e150);
    oC0_.x = _e152.x;
    oC0_.y = _e152.y;
    oC0_.z = _e152.z;
    let _e162 = c[1];
    oC0_.w = _e162.yyyy.w;
    let _e168 = oC0_;
    return Output(_e168);
}
