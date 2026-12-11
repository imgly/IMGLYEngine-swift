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
      url: "https://cdn.img.ly/packages/imgly/cesdk-swift/1.89.0-rc.0/IMGLYEngine-v1.89.0-rc.0.xcframework.zip",
      checksum: "ff69a76c488d912921cdc62f435936cf23557dbd9aa5eaf6cf4144fa35d7f4cd",
    ),
  ],
)
