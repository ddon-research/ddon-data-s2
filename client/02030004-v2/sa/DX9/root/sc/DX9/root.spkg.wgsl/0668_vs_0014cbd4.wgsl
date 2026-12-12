struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o0_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    let _e6 = v0_;
    r0_ = (_e4 * _e6.yyyy);
    let _e11 = v0_;
    let _e15 = c[1];
    let _e17 = r0_;
    r0_ = ((_e11.xxxx * _e15) + _e17);
    let _e22 = r0_;
    let _e25 = c[4];
    r0_ = (_e22 + _e25);
    let _e29 = r0_;
    r0_.w = vec4((1f / _e29.wwww.w)).w;
    let _e39 = r0_;
    let _e41 = r0_;
    let _e45 = c[6];
    let _e48 = ((_e39 * _e41.wwww) + -(_e45));
    r0_.x = _e48.x;
    r0_.y = _e48.y;
    r0_.z = _e48.z;
    let _e58 = c[7];
    let _e60 = r0_;
    r0_.w = vec4(dot(_e58.xyz, _e60.xyz)).w;
    let _e69 = r0_;
    r0_.w = vec4((1f / _e69.wwww.w)).w;
    let _e79 = r0_;
    let _e82 = r0_;
    let _e83 = (_e79.wwww * _e82);
    o1_.x = _e83.x;
    o1_.y = _e83.y;
    o1_.z = _e83.z;
    let _e93 = c[5];
    let _e97 = v0_;
    o0_.x = (-(_e93.xxxx) + _e97.xxxx).x;
    let _e105 = c[5];
    let _e108 = v0_;
    o0_.y = (_e105.yyyy + _e108.yyyy).y;
    let _e119 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e119.z;
    o0_.w = _e119.w;
    o1_.w = vec4<f32>(0f, 1f, 0f, 0f).xxxx.w;
    let _e135 = o0_;
    let _e137 = o1_;
    return Output(_e135, _e137);
}
