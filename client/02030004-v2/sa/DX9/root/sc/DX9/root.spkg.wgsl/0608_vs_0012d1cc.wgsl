struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> o4_: vec4<f32>;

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
    let _e62 = ((_e50.wwww * vec4<f32>(0f, 0.25f, 0.5f, 0.75f).yzww) + _e59.zzzz);
    r0_.x = _e62.x;
    r0_.y = _e62.y;
    r0_.z = _e62.z;
    let _e71 = r0_;
    let _e74 = v0_;
    let _e78 = c[2];
    r1_ = mix(_e78.xyxy, _e74.zwzw, _e71.xxyy);
    let _e83 = r0_;
    let _e86 = v0_;
    let _e90 = c[2];
    let _e91 = mix(_e90, _e86.zwzw, _e83.zzzz);
    r2_.x = _e91.x;
    r2_.y = _e91.y;
    let _e98 = r2_;
    let _e101 = c[3];
    let _e102 = max(_e98, _e101);
    r0_.x = _e102.x;
    r0_.y = _e102.y;
    let _e109 = r0_;
    let _e113 = c[3];
    let _e114 = min(_e109.xyxy, _e113);
    o2_.z = _e114.z;
    o2_.w = _e114.w;
    let _e121 = r1_;
    let _e124 = c[3];
    r0_ = max(_e121, _e124.xyxy);
    let _e129 = r0_;
    let _e133 = c[3];
    let _e134 = min(_e129.xyxy, _e133);
    o1_.z = _e134.z;
    o1_.w = _e134.w;
    let _e141 = r0_;
    let _e145 = c[3];
    let _e147 = min(_e141.zwzw, _e145.zwzw);
    o2_.x = _e147.x;
    o2_.y = _e147.y;
    let _e155 = c[2];
    let _e159 = c[2];
    r0_.x = (_e155.wwww + _e159.zzzz).x;
    let _e166 = r0_;
    let _e169 = v0_;
    let _e173 = c[2];
    let _e174 = mix(_e173, _e169.zwzw, _e166.xxxx);
    r1_.x = _e174.x;
    r1_.y = _e174.y;
    let _e181 = r1_;
    let _e184 = c[3];
    let _e185 = max(_e181, _e184);
    r0_.x = _e185.x;
    r0_.y = _e185.y;
    let _e192 = r0_;
    let _e195 = c[3];
    let _e197 = min(_e192, _e195.zwzw);
    o3_.x = _e197.x;
    o3_.y = _e197.y;
    let _e205 = c[1];
    let _e209 = v0_;
    o0_.x = (-(_e205.xxxx) + _e209.xxxx).x;
    let _e217 = c[1];
    let _e220 = v0_;
    o0_.y = (_e217.yyyy + _e220.yyyy).y;
    let _e231 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e231.z;
    o0_.w = _e231.w;
    let _e242 = vec4<f32>(0f, 0.25f, 0.5f, 0.75f).xxxx;
    o3_.z = _e242.z;
    o3_.w = _e242.w;
    let _e253 = vec4<f32>(0f, 0.25f, 0.5f, 0.75f).xxxx;
    let _e258 = textureSampleLevel(t0_, s0_, _e253.xy, _e253.w);
    r0_ = _e258;
    let _e261 = r0_;
    o4_.x = _e261.xxxx.x;
    let _e271 = vec4<f32>(0f, 0.25f, 0.5f, 0.75f).xxxx;
    o4_.y = _e271.y;
    o4_.z = _e271.z;
    o4_.w = _e271.w;
    let _e280 = o0_;
    let _e282 = o1_;
    let _e284 = o2_;
    let _e286 = o3_;
    let _e288 = o4_;
    return Output(_e280, _e282, _e284, _e286, _e288);
}
