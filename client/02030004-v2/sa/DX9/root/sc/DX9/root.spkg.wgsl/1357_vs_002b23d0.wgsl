struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
    @location(6) out_6_5_: vec4<f32>,
    @location(7) out_6_6_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> o6_: vec4<f32>;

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
    let _e58 = r0_;
    r1_ = ((_e50.wwww * vec4<f32>(0.125f, 0.25f, 0.375f, 0.5f)) + _e58.zzzz);
    let _e64 = r1_;
    let _e67 = v0_;
    let _e71 = c[2];
    r2_ = mix(_e71.xyxy, _e67.zwzw, _e64.xxyy);
    let _e76 = r1_;
    let _e79 = v0_;
    let _e83 = c[2];
    r3_ = mix(_e83.xyxy, _e79.zwzw, _e76.zzww);
    let _e88 = r3_;
    let _e91 = c[3];
    r1_ = max(_e88, _e91.xyxy);
    let _e96 = r2_;
    let _e99 = c[3];
    r2_ = max(_e96, _e99.xyxy);
    let _e104 = r2_;
    let _e108 = c[3];
    let _e109 = min(_e104.xyxy, _e108);
    o1_.z = _e109.z;
    o1_.w = _e109.w;
    let _e116 = r2_;
    let _e120 = c[3];
    let _e122 = min(_e116.zwzw, _e120.zwzw);
    o2_.x = _e122.x;
    o2_.y = _e122.y;
    let _e129 = r1_;
    let _e133 = c[3];
    let _e134 = min(_e129.xyxy, _e133);
    o2_.z = _e134.z;
    o2_.w = _e134.w;
    let _e141 = r1_;
    let _e145 = c[3];
    let _e147 = min(_e141.zwzw, _e145.zwzw);
    o3_.x = _e147.x;
    o3_.y = _e147.y;
    let _e154 = r0_;
    let _e163 = r0_;
    let _e166 = ((_e154.wwww * vec4<f32>(0f, 0.625f, 0.75f, 0.875f).yzww) + _e163.zzzz);
    r0_.x = _e166.x;
    r0_.y = _e166.y;
    r0_.z = _e166.z;
    let _e175 = r0_;
    let _e178 = v0_;
    let _e182 = c[2];
    r1_ = mix(_e182.xyxy, _e178.zwzw, _e175.xxyy);
    let _e187 = r0_;
    let _e190 = v0_;
    let _e194 = c[2];
    let _e195 = mix(_e194, _e190.zwzw, _e187.zzzz);
    r2_.x = _e195.x;
    r2_.y = _e195.y;
    let _e202 = r2_;
    let _e205 = c[3];
    let _e206 = max(_e202, _e205);
    r0_.x = _e206.x;
    r0_.y = _e206.y;
    let _e213 = r0_;
    let _e217 = c[3];
    let _e218 = min(_e213.xyxy, _e217);
    o4_.z = _e218.z;
    o4_.w = _e218.w;
    let _e225 = r1_;
    let _e228 = c[3];
    r0_ = max(_e225, _e228.xyxy);
    let _e233 = r0_;
    let _e237 = c[3];
    let _e238 = min(_e233.xyxy, _e237);
    o3_.z = _e238.z;
    o3_.w = _e238.w;
    let _e245 = r0_;
    let _e249 = c[3];
    let _e251 = min(_e245.zwzw, _e249.zwzw);
    o4_.x = _e251.x;
    o4_.y = _e251.y;
    let _e259 = c[2];
    let _e263 = c[2];
    r0_.x = (_e259.wwww + _e263.zzzz).x;
    let _e270 = r0_;
    let _e273 = v0_;
    let _e277 = c[2];
    let _e278 = mix(_e277, _e273.zwzw, _e270.xxxx);
    r1_.x = _e278.x;
    r1_.y = _e278.y;
    let _e285 = r1_;
    let _e288 = c[3];
    let _e289 = max(_e285, _e288);
    r0_.x = _e289.x;
    r0_.y = _e289.y;
    let _e296 = r0_;
    let _e299 = c[3];
    let _e301 = min(_e296, _e299.zwzw);
    o5_.x = _e301.x;
    o5_.y = _e301.y;
    let _e309 = c[1];
    let _e313 = v0_;
    o0_.x = (-(_e309.xxxx) + _e313.xxxx).x;
    let _e321 = c[1];
    let _e324 = v0_;
    o0_.y = (_e321.yyyy + _e324.yyyy).y;
    let _e335 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e335.z;
    o0_.w = _e335.w;
    let _e346 = vec4<f32>(0f, 0.625f, 0.75f, 0.875f).xxxx;
    o5_.z = _e346.z;
    o5_.w = _e346.w;
    let _e357 = vec4<f32>(0f, 0.625f, 0.75f, 0.875f).xxxx;
    let _e362 = textureSampleLevel(t0_, s0_, _e357.xy, _e357.w);
    r0_ = _e362;
    let _e365 = r0_;
    o6_.x = _e365.xxxx.x;
    let _e375 = vec4<f32>(0f, 0.625f, 0.75f, 0.875f).xxxx;
    o6_.y = _e375.y;
    o6_.z = _e375.z;
    o6_.w = _e375.w;
    let _e384 = o0_;
    let _e386 = o1_;
    let _e388 = o2_;
    let _e390 = o3_;
    let _e392 = o4_;
    let _e394 = o5_;
    let _e396 = o6_;
    return Output(_e384, _e386, _e388, _e390, _e392, _e394, _e396);
}
