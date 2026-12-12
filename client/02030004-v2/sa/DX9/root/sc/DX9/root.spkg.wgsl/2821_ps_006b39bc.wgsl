struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @location(5) in_v4_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e25 = vPos;
    let _e26 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e25);
    r0_.x = _e26.x;
    r0_.y = _e26.y;
    let _e33 = r0_;
    let _e36 = c[6];
    let _e38 = (_e33 * _e36.zwzw);
    r0_.x = _e38.x;
    r0_.y = _e38.y;
    let _e45 = v4_;
    let _e50 = textureSample(t0_, s0_, _e45.xy);
    r1_ = _e50;
    let _e53 = r1_;
    let _e56 = v1_;
    r0_.z = (_e53.wwww * _e56.wwww).z;
    let _e63 = r0_;
    let _e68 = textureSample(t1_, s1_, _e63.xy);
    r1_ = _e68;
    let _e71 = r1_;
    r0_.x = vec4(dot(_e71.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e86 = r0_;
    let _e90 = c[3];
    r0_.x = (_e86.xxxx + _e90.zzzz).x;
    let _e97 = r0_;
    r0_.x = vec4((1f / _e97.xxxx.w)).x;
    let _e108 = c[4];
    let _e111 = r0_;
    let _e114 = v3_;
    r0_.x = ((_e108.zzzz * _e111.xxxx) + -(_e114.zzzz)).x;
    let _e123 = r0_;
    let _e127 = v2_;
    r0_.x = (abs(_e123.xxxx) * _e127.wwww).x;
    let _e134 = r0_;
    r1_.x = min(_e134.xxxx, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e147 = r0_;
    let _e150 = r1_;
    let _e155 = c[5];
    r0_.x = ((_e147.zzzz * -(_e150.xxxx)) + _e155.xxxx).x;
    let _e163 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, -255f, -65025f).yyyy, vec4<f32>(-1f, -0f, -255f, -65025f).xxxx, (_e163.xxxx >= vec4(0f)));
    let _e183 = r0_;
    if ((((_e183.x < 0f) || (_e183.y < 0f)) || (_e183.z < 0f)) || (_e183.w < 0f)) {
        discard;
    }
    let _e197 = v0_;
    r0_.x = vec4((1f / _e197.yyyy.w)).x;
    let _e207 = r0_;
    let _e210 = v0_;
    r0_.x = (_e207.xxxx * _e210.xxxx).x;
    let _e217 = r0_;
    let _e226 = (_e217.xxxx * -(vec4<f32>(-1f, -0f, -255f, -65025f).xzww));
    r0_.x = _e226.x;
    r0_.y = _e226.y;
    r0_.z = _e226.z;
    let _e235 = r0_;
    let _e236 = fract(_e235);
    r0_.x = _e236.x;
    r0_.y = _e236.y;
    r0_.z = _e236.z;
    let _e245 = r0_;
    let _e255 = r0_;
    let _e257 = ((_e245.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e255);
    oC0_.x = _e257.x;
    oC0_.y = _e257.y;
    oC0_.z = _e257.z;
    let _e267 = c[5];
    oC0_.w = _e267.yyyy.w;
    let _e273 = oC0_;
    return Output(_e273);
}
