;; Auto-generated. Do not edit!


(when (boundp 'offboard_control::PosVelAcc)
  (if (not (find-package "OFFBOARD_CONTROL"))
    (make-package "OFFBOARD_CONTROL"))
  (shadow 'PosVelAcc (find-package "OFFBOARD_CONTROL")))
(unless (find-package "OFFBOARD_CONTROL::POSVELACC")
  (make-package "OFFBOARD_CONTROL::POSVELACC"))

(in-package "ROS")
;;//! \htmlinclude PosVelAcc.msg.html


(defclass offboard_control::PosVelAcc
  :super ros::object
  :slots (_timestamp _x_pos _y_pos _z_pos _x_ori _y_ori _z_ori _w_ori _x_vel _y_vel _z_vel _x_acc _y_acc _z_acc ))

(defmethod offboard_control::PosVelAcc
  (:init
   (&key
    ((:timestamp __timestamp) 0.0)
    ((:x_pos __x_pos) 0.0)
    ((:y_pos __y_pos) 0.0)
    ((:z_pos __z_pos) 0.0)
    ((:x_ori __x_ori) 0.0)
    ((:y_ori __y_ori) 0.0)
    ((:z_ori __z_ori) 0.0)
    ((:w_ori __w_ori) 0.0)
    ((:x_vel __x_vel) 0.0)
    ((:y_vel __y_vel) 0.0)
    ((:z_vel __z_vel) 0.0)
    ((:x_acc __x_acc) 0.0)
    ((:y_acc __y_acc) 0.0)
    ((:z_acc __z_acc) 0.0)
    )
   (send-super :init)
   (setq _timestamp (float __timestamp))
   (setq _x_pos (float __x_pos))
   (setq _y_pos (float __y_pos))
   (setq _z_pos (float __z_pos))
   (setq _x_ori (float __x_ori))
   (setq _y_ori (float __y_ori))
   (setq _z_ori (float __z_ori))
   (setq _w_ori (float __w_ori))
   (setq _x_vel (float __x_vel))
   (setq _y_vel (float __y_vel))
   (setq _z_vel (float __z_vel))
   (setq _x_acc (float __x_acc))
   (setq _y_acc (float __y_acc))
   (setq _z_acc (float __z_acc))
   self)
  (:timestamp
   (&optional __timestamp)
   (if __timestamp (setq _timestamp __timestamp)) _timestamp)
  (:x_pos
   (&optional __x_pos)
   (if __x_pos (setq _x_pos __x_pos)) _x_pos)
  (:y_pos
   (&optional __y_pos)
   (if __y_pos (setq _y_pos __y_pos)) _y_pos)
  (:z_pos
   (&optional __z_pos)
   (if __z_pos (setq _z_pos __z_pos)) _z_pos)
  (:x_ori
   (&optional __x_ori)
   (if __x_ori (setq _x_ori __x_ori)) _x_ori)
  (:y_ori
   (&optional __y_ori)
   (if __y_ori (setq _y_ori __y_ori)) _y_ori)
  (:z_ori
   (&optional __z_ori)
   (if __z_ori (setq _z_ori __z_ori)) _z_ori)
  (:w_ori
   (&optional __w_ori)
   (if __w_ori (setq _w_ori __w_ori)) _w_ori)
  (:x_vel
   (&optional __x_vel)
   (if __x_vel (setq _x_vel __x_vel)) _x_vel)
  (:y_vel
   (&optional __y_vel)
   (if __y_vel (setq _y_vel __y_vel)) _y_vel)
  (:z_vel
   (&optional __z_vel)
   (if __z_vel (setq _z_vel __z_vel)) _z_vel)
  (:x_acc
   (&optional __x_acc)
   (if __x_acc (setq _x_acc __x_acc)) _x_acc)
  (:y_acc
   (&optional __y_acc)
   (if __y_acc (setq _y_acc __y_acc)) _y_acc)
  (:z_acc
   (&optional __z_acc)
   (if __z_acc (setq _z_acc __z_acc)) _z_acc)
  (:serialization-length
   ()
   (+
    ;; float64 _timestamp
    8
    ;; float64 _x_pos
    8
    ;; float64 _y_pos
    8
    ;; float64 _z_pos
    8
    ;; float64 _x_ori
    8
    ;; float64 _y_ori
    8
    ;; float64 _z_ori
    8
    ;; float64 _w_ori
    8
    ;; float64 _x_vel
    8
    ;; float64 _y_vel
    8
    ;; float64 _z_vel
    8
    ;; float64 _x_acc
    8
    ;; float64 _y_acc
    8
    ;; float64 _z_acc
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float64 _timestamp
       (sys::poke _timestamp (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _x_pos
       (sys::poke _x_pos (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y_pos
       (sys::poke _y_pos (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _z_pos
       (sys::poke _z_pos (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _x_ori
       (sys::poke _x_ori (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y_ori
       (sys::poke _y_ori (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _z_ori
       (sys::poke _z_ori (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _w_ori
       (sys::poke _w_ori (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _x_vel
       (sys::poke _x_vel (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y_vel
       (sys::poke _y_vel (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _z_vel
       (sys::poke _z_vel (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _x_acc
       (sys::poke _x_acc (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y_acc
       (sys::poke _y_acc (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _z_acc
       (sys::poke _z_acc (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float64 _timestamp
     (setq _timestamp (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _x_pos
     (setq _x_pos (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y_pos
     (setq _y_pos (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _z_pos
     (setq _z_pos (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _x_ori
     (setq _x_ori (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y_ori
     (setq _y_ori (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _z_ori
     (setq _z_ori (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _w_ori
     (setq _w_ori (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _x_vel
     (setq _x_vel (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y_vel
     (setq _y_vel (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _z_vel
     (setq _z_vel (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _x_acc
     (setq _x_acc (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y_acc
     (setq _y_acc (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _z_acc
     (setq _z_acc (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(setf (get offboard_control::PosVelAcc :md5sum-) "1e9b51c41aab2383e23efb21bcb67b24")
(setf (get offboard_control::PosVelAcc :datatype-) "offboard_control/PosVelAcc")
(setf (get offboard_control::PosVelAcc :definition-)
      "float64 timestamp
float64 x_pos
float64 y_pos
float64 z_pos
float64 x_ori
float64 y_ori
float64 z_ori
float64 w_ori
float64 x_vel
float64 y_vel
float64 z_vel
float64 x_acc
float64 y_acc
float64 z_acc
")



(provide :offboard_control/PosVelAcc "1e9b51c41aab2383e23efb21bcb67b24")


