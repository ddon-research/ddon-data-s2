struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
    @location(6) out_6_5_: vec4<f32>,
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
var<private> o0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> o5_: vec4<f32>;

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
    r1_ = ((_e50.wwww * vec4<f32>(0.14285715f, 0.2857143f, 0.42857143f, 0.5714286f)) + _e58.zzzz);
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
    r0_ = ((_e154.wwww * vec4<f32>(0f, 0.71428573f, 0.85714287f, 1f).yyzz) + _e163.zzzz);
    let _e169 = r0_;
    let _e171 = v0_;
    let _e175 = c[2];
    r1_ = mix(_e175.xyxy, _e171.zwzw, _e169);
    let _e180 = r1_;
    let _e183 = c[3];
    r0_ = max(_e180, _e183.xyxy);
    let _e188 = r0_;
    let _e192 = c[3];
    let _e193 = min(_e188.xyxy, _e192);
    o3_.z = _e193.z;
    o3_.w = _e193.w;
    let _e201 = c[2];
    let _e205 = c[2];
    r0_.x = (_e201.wwww + _e205.zzzz).x;
    let _e212 = r0_;
    let _e215 = v0_;
    let _e219 = c[2];
    let _e220 = mix(_e219, _e215.zwzw, _e212.xxxx);
    r1_.x = _e220.x;
    r1_.y = _e220.y;
    let _e227 = r1_;
    let _e230 = c[3];
    let _e231 = max(_e227, _e230);
    r0_.x = _e231.x;
    r0_.y = _e231.y;
    let _e238 = r0_;
    let _e242 = c[3];
    o4_ = min(_e238.zwxy, _e242.zwzw);
    let _e248 = c[1];
    let _e252 = v0_;
    o0_.x = (-(_e248.xxxx) + _e252.xxxx).x;
    let _e260 = c[1];
    let _e263 = v0_;
    o0_.y = (_e260.yyyy + _e263.yyyy).y;
    let _e274 = vec4<f32>(0f, 0.71428573f, 0.85714287f, 1f).xyxw;
    o0_.z = _e274.z;
    o0_.w = _e274.w;
    let _e285 = vec4<f32>(0f, 0.71428573f, 0.85714287f, 1f).xxxx;
    let _e290 = textureSampleLevel(t0_, s0_, _e285.xy, _e285.w);
    r0_ = _e290;
    let _e293 = r0_;
    o5_.x = _e293.xxxx.x;
    let _e303 = vec4<f32>(0f, 0.71428573f, 0.85714287f, 1f).xxxx;
    o5_.y = _e303.y;
    o5_.z = _e303.z;
    o5_.w = _e303.w;
    let _e312 = o0_;
    let _e314 = o1_;
    let _e316 = o2_;
    let _e318 = o3_;
    let _e320 = o4_;
    let _e322 = o5_;
    return Output(_e312, _e314, _e316, _e318, _e320, _e322);
}
