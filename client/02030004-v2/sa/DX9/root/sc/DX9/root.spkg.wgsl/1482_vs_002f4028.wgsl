struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> o3_: vec4<f32>;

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
    r0_.z = _e43.z;
    r0_.w = _e43.w;
    let _e50 = r0_;
    let _e59 = r0_;
    r0_ = ((_e50.wwww * vec4<f32>(0f, 0.33333334f, 0.6666667f, 1f).yyzz) + _e59.zzzz);
    let _e65 = r0_;
    let _e67 = v0_;
    let _e71 = c[2];
    r1_ = mix(_e71.xyxy, _e67.zwzw, _e65);
    let _e76 = r1_;
    let _e79 = c[3];
    r0_ = max(_e76, _e79.xyxy);
    let _e84 = r0_;
    let _e88 = c[3];
    let _e89 = min(_e84.xyxy, _e88);
    o1_.z = _e89.z;
    o1_.w = _e89.w;
    let _e97 = c[2];
    let _e101 = c[2];
    r0_.x = (_e97.wwww + _e101.zzzz).x;
    let _e108 = r0_;
    let _e111 = v0_;
    let _e115 = c[2];
    let _e116 = mix(_e115, _e111.zwzw, _e108.xxxx);
    r1_.x = _e116.x;
    r1_.y = _e116.y;
    let _e123 = r1_;
    let _e126 = c[3];
    let _e127 = max(_e123, _e126);
    r0_.x = _e127.x;
    r0_.y = _e127.y;
    let _e134 = r0_;
    let _e138 = c[3];
    o2_ = min(_e134.zwxy, _e138.zwzw);
    let _e144 = c[1];
    let _e148 = v0_;
    o0_.x = (-(_e144.xxxx) + _e148.xxxx).x;
    let _e156 = c[1];
    let _e159 = v0_;
    o0_.y = (_e156.yyyy + _e159.yyyy).y;
    let _e170 = vec4<f32>(0f, 0.33333334f, 0.6666667f, 1f).xyxw;
    o0_.z = _e170.z;
    o0_.w = _e170.w;
    let _e181 = vec4<f32>(0f, 0.33333334f, 0.6666667f, 1f).xxxx;
    let _e186 = textureSampleLevel(t0_, s0_, _e181.xy, _e181.w);
    r0_ = _e186;
    let _e189 = r0_;
    o3_.x = _e189.xxxx.x;
    let _e199 = vec4<f32>(0f, 0.33333334f, 0.6666667f, 1f).xxxx;
    o3_.y = _e199.y;
    o3_.z = _e199.z;
    o3_.w = _e199.w;
    let _e208 = o0_;
    let _e210 = o1_;
    let _e212 = o2_;
    let _e214 = o3_;
    return Output(_e208, _e210, _e212, _e214);
}
