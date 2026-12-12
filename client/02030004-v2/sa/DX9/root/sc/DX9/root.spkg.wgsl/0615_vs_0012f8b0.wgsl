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
    let _e58 = r0_;
    let _e61 = ((_e50.wwww * vec4<f32>(0.25f, 0.5f, 0.75f, 0f)) + _e58.zzzz);
    r0_.x = _e61.x;
    r0_.y = _e61.y;
    r0_.z = _e61.z;
    let _e70 = r0_;
    let _e73 = v0_;
    let _e77 = c[2];
    r1_ = mix(_e77.xyxy, _e73.zwzw, _e70.xxyy);
    let _e82 = r0_;
    let _e85 = v0_;
    let _e89 = c[2];
    let _e90 = mix(_e89, _e85.zwzw, _e82.zzzz);
    r2_.x = _e90.x;
    r2_.y = _e90.y;
    let _e97 = r2_;
    let _e100 = c[3];
    let _e101 = max(_e97, _e100);
    r0_.x = _e101.x;
    r0_.y = _e101.y;
    let _e108 = r0_;
    let _e112 = c[3];
    let _e113 = min(_e108.xyxy, _e112);
    o2_.z = _e113.z;
    o2_.w = _e113.w;
    let _e120 = r1_;
    let _e123 = c[3];
    r0_ = max(_e120, _e123.xyxy);
    let _e128 = r0_;
    let _e132 = c[3];
    let _e133 = min(_e128.xyxy, _e132);
    o1_.z = _e133.z;
    o1_.w = _e133.w;
    let _e140 = r0_;
    let _e144 = c[3];
    let _e146 = min(_e140.zwzw, _e144.zwzw);
    o2_.x = _e146.x;
    o2_.y = _e146.y;
    let _e154 = c[2];
    let _e158 = c[2];
    r0_.x = (_e154.wwww + _e158.zzzz).x;
    let _e165 = r0_;
    let _e168 = v0_;
    let _e172 = c[2];
    let _e173 = mix(_e172, _e168.zwzw, _e165.xxxx);
    r1_.x = _e173.x;
    r1_.y = _e173.y;
    let _e180 = r1_;
    let _e183 = c[3];
    let _e184 = max(_e180, _e183);
    r0_.x = _e184.x;
    r0_.y = _e184.y;
    let _e191 = r0_;
    let _e194 = c[3];
    let _e196 = min(_e191, _e194.zwzw);
    o3_.x = _e196.x;
    o3_.y = _e196.y;
    let _e204 = c[1];
    let _e208 = v0_;
    o0_.x = (-(_e204.xxxx) + _e208.xxxx).x;
    let _e216 = c[1];
    let _e219 = v0_;
    o0_.y = (_e216.yyyy + _e219.yyyy).y;
    let _e230 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e230.z;
    o0_.w = _e230.w;
    let _e241 = vec4<f32>(0.25f, 0.5f, 0.75f, 0f).wwww;
    o3_.z = _e241.z;
    o3_.w = _e241.w;
    o4_ = vec4<f32>(0f, 1f, 0f, 0f).yxxx;
    let _e255 = o0_;
    let _e257 = o1_;
    let _e259 = o2_;
    let _e261 = o3_;
    let _e263 = o4_;
    return Output(_e255, _e257, _e259, _e261, _e263);
}
