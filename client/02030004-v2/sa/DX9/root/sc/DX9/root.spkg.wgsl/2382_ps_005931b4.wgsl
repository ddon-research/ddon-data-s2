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
    let _e27 = c[3];
    r0_.x = (_e23.wwww * _e27.wwww).x;
    let _e35 = c[3];
    r1_.w = _e35.wwww.w;
    let _e41 = r0_;
    let _e44 = r1_;
    let _e49 = c[1];
    r0_.y = ((_e41.wwww * -(_e44.wwww)) + _e49.xxxx).y;
    let _e57 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e57.yyyy >= vec4(0f)));
    let _e77 = r1_;
    if ((((_e77.x < 0f) || (_e77.y < 0f)) || (_e77.z < 0f)) || (_e77.w < 0f)) {
        discard;
    }
    let _e97 = vPos;
    let _e99 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e97.xxyw);
    r0_.y = _e99.y;
    r0_.z = _e99.z;
    let _e106 = r0_;
    let _e110 = c[2];
    r0_.x = (_e106.xxxx * _e110.xxxx).x;
    let _e117 = r0_;
    let _e120 = c[4];
    let _e122 = (_e117 * _e120.xxyw);
    r0_.y = _e122.y;
    r0_.z = _e122.z;
    let _e129 = r0_;
    let _e130 = _e129.yzzw;
    let _e135 = textureSample(t1_, s1_, _e130.xy);
    r1_ = _e135;
    let _e138 = r0_;
    let _e141 = v1_;
    let _e144 = r1_;
    r0_.x = ((_e138.xxxx * _e141.wwww) + -(_e144.xxxx)).x;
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
