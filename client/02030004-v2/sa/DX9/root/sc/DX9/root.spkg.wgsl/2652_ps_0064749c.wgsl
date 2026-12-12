struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    r0_ = _e4;
    let _e7 = v0_;
    let _e9 = r0_;
    let _e12 = c[3];
    r0_ = ((_e7 * _e9) + _e12);
    let _e17 = r0_;
    r1_.x = vec4(dot(_e17.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e32 = c[4];
    let _e34 = r1_;
    let _e37 = r0_;
    r2_ = mix(_e37, _e34.xxxx, _e32);
    let _e41 = r2_;
    let _e46 = c[1];
    r0_.x = (-(_e41.wwww) + _e46.xxxx).x;
    let _e53 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e53.xxxx >= vec4(0f)));
    let _e73 = r0_;
    if ((((_e73.x < 0f) || (_e73.y < 0f)) || (_e73.z < 0f)) || (_e73.w < 0f)) {
        discard;
    }
    let _e87 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e87.xxxx.w))).x;
    let _e97 = r2_;
    r0_.y = vec4(inverseSqrt(abs(_e97.yyyy.w))).y;
    let _e107 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e107.zzzz.w))).z;
    let _e117 = r0_;
    oC0_.x = vec4((1f / _e117.xxxx.w)).x;
    let _e127 = r0_;
    oC0_.y = vec4((1f / _e127.yyyy.w)).y;
    let _e137 = r0_;
    oC0_.z = vec4((1f / _e137.zzzz.w)).z;
    let _e147 = r2_;
    oC0_.w = _e147.wwww.w;
    let _e153 = oC0_;
    return Output(_e153);
}
