struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    let _e10 = c[2];
    let _e12 = (-(_e6) + _e10.zwzw);
    r0_.x = _e12.x;
    r0_.y = _e12.y;
    let _e19 = r0_;
    r1_.x = vec4((1f / _e19.xxxx.w)).x;
    let _e29 = r0_;
    r1_.y = vec4((1f / _e29.yyyy.w)).y;
    let _e39 = r1_;
    let _e41 = v1_;
    let _e42 = (_e39 * _e41);
    r0_.x = _e42.x;
    r0_.y = _e42.y;
    let _e49 = r0_;
    let _e52 = fract(abs(_e49.xyxy));
    r0_.z = _e52.z;
    r0_.w = _e52.w;
    let _e59 = r0_;
    let _e61 = r0_;
    let _e64 = r0_;
    let _e70 = select(-(_e64.zwzw), _e61.zwzw, (_e59 >= vec4(0f)));
    r0_.x = _e70.x;
    r0_.y = _e70.y;
    let _e77 = r0_;
    let _e80 = c[2];
    let _e84 = c[2];
    let _e85 = mix(_e84, _e80.zwzw, _e77);
    r1_.x = _e85.x;
    r1_.y = _e85.y;
    let _e92 = r1_;
    let _e97 = textureSample(t0_, s0_, _e92.xy);
    r0_ = _e97;
    let _e100 = r0_;
    let _e102 = r0_;
    let _e103 = (_e100 * _e102);
    r0_.x = _e103.x;
    r0_.y = _e103.y;
    r0_.z = _e103.z;
    let _e112 = r0_;
    let _e114 = v0_;
    r0_ = (_e112 * _e114);
    let _e119 = c[3];
    r1_ = _e119;
    let _e122 = r0_;
    let _e124 = r1_;
    let _e127 = c[4];
    r0_ = ((_e122 * _e124) + _e127);
    let _e132 = r0_;
    r1_.x = vec4(dot(_e132.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e147 = c[5];
    let _e149 = r1_;
    let _e152 = r0_;
    r2_ = mix(_e152, _e149.xxxx, _e147);
    let _e156 = v1_;
    let _e157 = _e156.zwzw;
    let _e162 = textureSample(t1_, s1_, _e157.xy);
    r0_ = _e162;
    let _e165 = r0_;
    let _e168 = r2_;
    r0_.y = (_e165.xxxx * _e168.wwww).y;
    let _e175 = r2_;
    let _e178 = r0_;
    let _e183 = c[1];
    r0_.x = ((_e175.wwww * -(_e178.xxxx)) + _e183.xxxx).x;
    let _e191 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e191.xxxx >= vec4(0f)));
    let _e211 = r1_;
    if ((((_e211.x < 0f) || (_e211.y < 0f)) || (_e211.z < 0f)) || (_e211.w < 0f)) {
        discard;
    }
    let _e225 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e225.xxxx.w))).x;
    let _e235 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e235.yyyy.w))).z;
    let _e245 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e245.zzzz.w))).w;
    let _e255 = r0_;
    oC0_.x = vec4((1f / _e255.xxxx.w)).x;
    let _e265 = r0_;
    oC0_.y = vec4((1f / _e265.zzzz.w)).y;
    let _e275 = r0_;
    oC0_.z = vec4((1f / _e275.wwww.w)).z;
    let _e285 = r0_;
    oC0_.w = _e285.yyyy.w;
    let _e291 = oC0_;
    return Output(_e291);
}
