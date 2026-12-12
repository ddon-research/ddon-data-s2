struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e21 = vPos;
    let _e22 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e21);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    let _e29 = r0_;
    let _e32 = c[6];
    let _e34 = (_e29 * _e32.zwzw);
    r0_.x = _e34.x;
    r0_.y = _e34.y;
    let _e41 = r0_;
    let _e46 = textureSample(t0_, s0_, _e41.xy);
    r0_ = _e46;
    let _e49 = r0_;
    r0_.x = vec4(dot(_e49.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e64 = r0_;
    let _e68 = c[3];
    r0_.x = (_e64.xxxx + _e68.zzzz).x;
    let _e75 = r0_;
    r0_.x = vec4((1f / _e75.xxxx.w)).x;
    let _e86 = c[4];
    let _e89 = r0_;
    let _e92 = v2_;
    r0_.x = ((_e86.zzzz * _e89.xxxx) + -(_e92.zzzz)).x;
    let _e101 = r0_;
    let _e105 = v1_;
    r0_.x = (abs(_e101.xxxx) * _e105.wwww).x;
    let _e112 = r0_;
    r1_.x = min(_e112.xxxx, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e125 = r1_;
    let _e128 = v0_;
    r0_.x = (_e125.xxxx * _e128.wwww).x;
    let _e135 = v0_;
    let _e138 = r1_;
    let _e143 = c[7];
    r0_.y = ((_e135.wwww * -(_e138.xxxx)) + _e143.xxxx).y;
    let _e151 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e151.yyyy >= vec4(0f)));
    let _e171 = r1_;
    if ((((_e171.x < 0f) || (_e171.y < 0f)) || (_e171.z < 0f)) || (_e171.w < 0f)) {
        discard;
    }
    let _e186 = c[5];
    let _e189 = v0_;
    let _e191 = (_e186.xxxx * _e189.xxyz);
    r0_.y = _e191.y;
    r0_.z = _e191.z;
    r0_.w = _e191.w;
    let _e200 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e200.yyyy.w))).y;
    let _e210 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e210.zzzz.w))).z;
    let _e220 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e220.wwww.w))).w;
    let _e230 = r0_;
    oC0_.x = vec4((1f / _e230.yyyy.w)).x;
    let _e240 = r0_;
    oC0_.y = vec4((1f / _e240.zzzz.w)).y;
    let _e250 = r0_;
    oC0_.z = vec4((1f / _e250.wwww.w)).z;
    let _e260 = r0_;
    oC0_.w = _e260.xxxx.w;
    let _e266 = oC0_;
    return Output(_e266);
}
