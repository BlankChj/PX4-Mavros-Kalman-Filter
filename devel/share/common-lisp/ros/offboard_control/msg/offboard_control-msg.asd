
(cl:in-package :asdf)

(defsystem "offboard_control-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "PosVelAcc" :depends-on ("_package_PosVelAcc"))
    (:file "_package_PosVelAcc" :depends-on ("_package"))
  ))