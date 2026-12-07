// swift-tools-version:6.3.3
import PackageDescription

let package = Package(
  name: "IMGLYEngine",
  platforms: [.iOS(.v14), .macOS(.v12)],
  products: [
    .library(name: "IMGLYEngine", targets: ["IMGLYEngine"]),
  ],
  targets: [
    .binaryTarget(
      name: "IMGLYEngine",
      url: "https://cdn.img.ly/packages/imgly/cesdk-swift/1.88.0-rc.2/IMGLYEngine-v1.88.0-rc.2.xcframework.zip",
      checksum: "cf0b0d142dfa3103e1e772156b689d0b3e8a52743e5dac3596dbbf1a7e62a74d",
    ),
  ],
)
