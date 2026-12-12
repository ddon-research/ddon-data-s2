struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    let _e7 = v0_;
    let _e11 = c[2];
    let _e12 = mix(_e11, _e7.zwzw, _e4.zzzz);
    r0_.x = _e12.x;
    r0_.y = _e12.y;
    let _e19 = r0_;
    let _e22 = c[3];
    let _e23 = max(_e19, _e22);
    r0_.x = _e23.x;
    r0_.y = _e23.y;
    let _e30 = r0_;
    let _e33 = c[3];
    let _e35 = min(_e30, _e33.zwzw);
    o1_.x = _e35.x;
    o1_.y = _e35.y;
    let _e43 = c[2];
    let _e47 = c[2];
    r0_.x = (_e43.wwww + _e47.zzzz).x;
    let _e54 = r0_;
    let _e57 = v0_;
    let _e61 = c[2];
    let _e62 = mix(_e61, _e57.zwzw, _e54.xxxx);
    r1_.x = _e62.x;
    r1_.y = _e62.y;
    let _e69 = r1_;
    let _e72 = c[3];
    let _e73 = max(_e69, _e72);
    r0_.x = _e73.x;
    r0_.y = _e73.y;
    let _e80 = r0_;
    let _e84 = c[3];
    let _e85 = min(_e80.xyxy, _e84);
    o1_.z = _e85.z;
    o1_.w = _e85.w;
    let _e93 = c[1];
    let _e97 = v0_;
    o0_.x = (-(_e93.xxxx) + _e97.xxxx).x;
    let _e105 = c[1];
    let _e108 = v0_;
    o0_.y = (_e105.yyyy + _e108.yyyy).y;
    let _e119 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e119.z;
    o0_.w = _e119.w;
    let _e130 = vec4<f32>(0f, 1f, 0f, 0f).xxxx;
    let _e135 = textureSampleLevel(t0_, s0_, _e130.xy, _e130.w);
    r0_ = _e135;
    let _e138 = r0_;
    o2_.x = _e138.xxxx.x;
    let _e148 = vec4<f32>(0f, 1f, 0f, 0f).xxxx;
    o2_.y = _e148.y;
    o2_.z = _e148.z;
    o2_.w = _e148.w;
    let _e157 = o0_;
    let _e159 = o1_;
    let _e161 = o2_;
    return Output(_e157, _e159, _e161);
}
