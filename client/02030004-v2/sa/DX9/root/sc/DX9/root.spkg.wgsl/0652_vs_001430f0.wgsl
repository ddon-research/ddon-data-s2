struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o4_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    let _e9 = v0_;
    let _e13 = c[2];
    let _e14 = mix(_e13, _e9.zwzw, _e6.zzzz);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    let _e21 = r0_;
    let _e24 = c[3];
    let _e25 = max(_e21, _e24);
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e32 = r0_;
    let _e35 = c[3];
    let _e37 = min(_e32, _e35.zwzw);
    o1_.x = _e37.x;
    o1_.y = _e37.y;
    let _e45 = c[2];
    r0_.z = _e45.z;
    r0_.w = _e45.w;
    let _e52 = r0_;
    let _e60 = r0_;
    let _e63 = ((_e52.wwww * vec4<f32>(0.25f, 0.5f, 0.75f, 0f)) + _e60.zzzz);
    r0_.x = _e63.x;
    r0_.y = _e63.y;
    r0_.z = _e63.z;
    let _e72 = r0_;
    let _e75 = v0_;
    let _e79 = c[2];
    r1_ = mix(_e79.xyxy, _e75.zwzw, _e72.xxyy);
    let _e84 = r0_;
    let _e87 = v0_;
    let _e91 = c[2];
    let _e92 = mix(_e91, _e87.zwzw, _e84.zzzz);
    r2_.x = _e92.x;
    r2_.y = _e92.y;
    let _e99 = r2_;
    let _e102 = c[3];
    let _e103 = max(_e99, _e102);
    r0_.x = _e103.x;
    r0_.y = _e103.y;
    let _e110 = r0_;
    let _e114 = c[3];
    let _e115 = min(_e110.xyxy, _e114);
    o2_.z = _e115.z;
    o2_.w = _e115.w;
    let _e122 = r1_;
    let _e125 = c[3];
    r0_ = max(_e122, _e125.xyxy);
    let _e130 = r0_;
    let _e134 = c[3];
    let _e135 = min(_e130.xyxy, _e134);
    o1_.z = _e135.z;
    o1_.w = _e135.w;
    let _e142 = r0_;
    let _e146 = c[3];
    let _e148 = min(_e142.zwzw, _e146.zwzw);
    o2_.x = _e148.x;
    o2_.y = _e148.y;
    let _e156 = c[2];
    let _e160 = c[2];
    r0_.x = (_e156.wwww + _e160.zzzz).x;
    let _e167 = r0_;
    let _e170 = v0_;
    let _e174 = c[2];
    let _e175 = mix(_e174, _e170.zwzw, _e167.xxxx);
    r1_.x = _e175.x;
    r1_.y = _e175.y;
    let _e182 = r1_;
    let _e185 = c[3];
    let _e186 = max(_e182, _e185);
    r0_.x = _e186.x;
    r0_.y = _e186.y;
    let _e193 = r0_;
    let _e196 = c[3];
    let _e198 = min(_e193, _e196.zwzw);
    o3_.x = _e198.x;
    o3_.y = _e198.y;
    let _e206 = c[1];
    let _e210 = v0_;
    o0_.x = (-(_e206.xxxx) + _e210.xxxx).x;
    let _e218 = c[1];
    let _e221 = v0_;
    o0_.y = (_e218.yyyy + _e221.yyyy).y;
    let _e232 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e232.z;
    o0_.w = _e232.w;
    let _e239 = v1_;
    let _e240 = _e239.xyxy;
    o3_.z = _e240.z;
    o3_.w = _e240.w;
    o4_ = vec4<f32>(0f, 1f, 0f, 0f).yxxx;
    let _e254 = o0_;
    let _e256 = o1_;
    let _e258 = o2_;
    let _e260 = o3_;
    let _e262 = o4_;
    return Output(_e254, _e256, _e258, _e260, _e262);
}
